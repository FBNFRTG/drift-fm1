/* SPDX-License-Identifier: GPL-3.0-only
 * Steps: quarter notes / 16 microsteps. Tape: 1/64-note recording grid.
 * Fixed bounded event pool. A newly recorded event plays on the next pass.
 */
#define DR_EVENTS 64u
typedef struct {uint16_t at,len;uint8_t note,vel;} drift_event_t;
typedef struct {uint32_t magic;uint8_t count,rsv[3];drift_event_t e[DR_EVENTS];} drift_pattern_t;
#define DR_PATTERN_MAGIC 0x31505344u
static drift_pattern_t dr_pattern;
static uint32_t dr_born[DR_EVENTS],dr_start[128];
static uint8_t dr_pending[128],dr_step,dr_micro,dr_edit,dr_overflow,dr_last_mode,dr_pattern_dirty;
static uint32_t drift_units(void){return trk[0].p[P_DMODE]==1?(uint32_t)clamp(trk[0].p[P_DSTEPS],1,64)*16u:(uint32_t)clamp(trk[0].p[P_DLEN],1,16)*64u;}
static void drift_pattern_clear(void){memset(&dr_pattern,0,sizeof dr_pattern);dr_pattern.magic=DR_PATTERN_MAGIC;memset(dr_born,0,sizeof dr_born);memset(dr_pending,0,sizeof dr_pending);dr_overflow=dr_pattern_dirty=0;}
static void drift_event_remove(uint32_t i){
 if(i>=dr_pattern.count)return;dr_pattern_dirty=1;
 for(uint32_t k=0;k<128;k++)if(dr_pending[k]){if(dr_pending[k]==i+1)dr_pending[k]=0;else if(dr_pending[k]>i+1)dr_pending[k]--;}
 for(uint32_t j=i+1;j<dr_pattern.count;j++){dr_pattern.e[j-1]=dr_pattern.e[j];dr_born[j-1]=dr_born[j];}dr_pattern.count--;
}
static int drift_event_add(uint32_t at,uint32_t len,uint32_t note,uint32_t vel,uint32_t born){
 if(dr_pattern.count>=DR_EVENTS){dr_overflow=1;return -1;}
 dr_pattern_dirty=1;uint32_t i=dr_pattern.count++;dr_pattern.e[i]=(drift_event_t){(uint16_t)at,(uint16_t)clamp(len,1,1024),(uint8_t)note,(uint8_t)vel};dr_born[i]=born;return i;
}
static uint32_t drift_tape_time(void){return drift_gen.cycle*drift_units()+(uint32_t)((uint64_t)drift_gen.pos*drift_units()/drift_loop_samples());}
static void drift_live_on(uint32_t note,uint32_t vel){
 if(note>=128)return;
 if(trk[0].p[P_DMODE]==1 && dr_edit){
  uint32_t at=dr_step*16u+dr_micro;
  for(uint32_t i=0;i<dr_pattern.count;i++)if(dr_pattern.e[i].at==at&&dr_pattern.e[i].note==note){drift_event_remove(i);return;}
  drift_event_add(at,clamp(trk[0].p[P_DGATE],1,127),note,vel,0);
 }else if(trk[0].p[P_DMODE]==2 && song.playing && trk[0].p[P_DREC]){
  if(dr_pending[note])drift_live_off(note);
  uint32_t now=drift_tape_time();int i=drift_event_add(now%drift_units(),1,note,vel,drift_gen.cycle+1);
  if(i>=0){dr_pending[note]=(uint8_t)(i+1);dr_start[note]=now;}
 }
}
static void drift_live_off(uint32_t note){
 if(note>=128||!dr_pending[note])return;
 uint32_t i=dr_pending[note]-1;dr_pending[note]=0;
 if(i<dr_pattern.count)dr_pattern.e[i].len=(uint16_t)clamp(drift_tape_time()-dr_start[note],1,drift_units());
}
static void drift_custom_range(uint32_t start,uint32_t end,uint32_t len){
 uint32_t units=drift_units();
 for(uint32_t i=0;i<dr_pattern.count;){
  drift_event_t *e=&dr_pattern.e[i];uint32_t due=(uint32_t)((uint64_t)e->at*len/units);
  if(e->at<units && due>=start && due<end && dr_born[i]<=drift_gen.cycle){
   if(drift_gen.off[e->note])trk_note_off(&trk[0],e->note);
   trk_note_on(&trk[0],e->note,e->vel);drift_gen.off[e->note]=beat_samples()*e->len/16u;
   /* Monitor the previous pass before replacing this section. */
   if(trk[0].p[P_DMODE]==2 && trk[0].p[P_DREC] && trk[0].p[P_DOVER]){drift_event_remove(i);continue;}
  }i++;
 }
}
static void drift_custom_tick(uint32_t n){
 if(dr_last_mode!=trk[0].p[P_DMODE]){drift_release();dr_last_mode=(uint8_t)trk[0].p[P_DMODE];}
 if(!song.playing){if(drift_gen.was_playing){for(uint32_t i=0;i<128;i++)drift_live_off(i);drift_release();}drift_gen.was_playing=0;drift_gen.pos=0;return;}
 if(!drift_gen.was_playing){drift_gen.pos=0;drift_gen.cycle=0;memset(dr_born,0,sizeof dr_born);}drift_gen.was_playing=1;
 for(uint32_t i=0;i<128;i++)if(drift_gen.off[i]){if(drift_gen.off[i]<=n){trk_note_off(&trk[0],i);drift_gen.off[i]=0;}else drift_gen.off[i]-=n;}
 uint32_t len=drift_loop_samples();drift_gen.pos%=len;
 while(n){uint32_t part=n<len-drift_gen.pos?n:len-drift_gen.pos;drift_custom_range(drift_gen.pos,drift_gen.pos+part,len);drift_gen.pos+=part;n-=part;if(drift_gen.pos>=len){drift_gen.pos=0;drift_gen.cycle++;}}
 for(uint32_t i=0;i<128;i++)if(dr_pending[i]){uint32_t k=dr_pending[i]-1;if(k<dr_pattern.count)dr_pattern.e[k].len=(uint16_t)clamp(drift_tape_time()-dr_start[i],1,drift_units());}
}
