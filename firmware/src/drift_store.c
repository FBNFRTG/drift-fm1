/* SPDX-License-Identifier: GPL-3.0-only
 * Eight 64-event patterns per A/B-backed legacy project object. Patch bank
 * addresses and 192-byte records stay unchanged. No sample area is touched.
 */
#define DR_BANK_MAGIC 0x31425344u
typedef struct {uint32_t magic;drift_pattern_t p[8];} drift_bank_t;
_Static_assert(sizeof(drift_bank_t)<=ST_PAYLOAD_MAX,"DRIFT pattern bank fits storage");
static int drift_pattern_valid(const drift_pattern_t *p){
 if(!p->magic)return 1;if(p->magic!=DR_PATTERN_MAGIC||p->count>DR_EVENTS)return 0;
 for(uint32_t i=0;i<p->count;i++)if(p->e[i].at>=1024||!p->e[i].len||p->e[i].len>1024||p->e[i].note>127||!p->e[i].vel||p->e[i].vel>127)return 0;return 1;
}
static int drift_bank_valid(const void *raw,uint32_t len){
 const drift_bank_t *b=raw;if(len!=sizeof *b||b->magic!=DR_BANK_MAGIC)return 0;
 for(uint32_t i=0;i<8;i++)if(!drift_pattern_valid(&b->p[i]))return 0;return 1;
}
static const uint8_t *drift_bank_read(uint32_t bank,uint32_t *len){
 *len=0;if(bank>=4)return 0;
 int n=st_load(OBJ_PROJECT0+bank,proj_wire.raw,sizeof proj_wire.raw);
 if(n>0&&drift_bank_valid(proj_wire.raw,n))*len=(uint32_t)n;return proj_wire.raw;
}
static void drift_pattern_load(uint32_t slot){
 drift_pattern_clear();uint32_t len;const drift_bank_t *b=(const drift_bank_t *)drift_bank_read(slot/8,&len);
 if(len && b->p[slot%8].magic==DR_PATTERN_MAGIC)memcpy(&dr_pattern,&b->p[slot%8],sizeof dr_pattern);
}
static int drift_pattern_save(uint32_t slot){
 if(slot>=32||transport_busy())return 1;uint32_t len;drift_bank_t *b=(drift_bank_t *)drift_bank_read(slot/8,&len);
 if(!len){memset(b,0,sizeof *b);b->magic=DR_BANK_MAGIC;}
 memcpy(&b->p[slot%8],&dr_pattern,sizeof dr_pattern);return st_save(OBJ_PROJECT0+slot/8,b,sizeof *b);
}

/* Session snapshot: separate A/B autosave object, never overwrites a named patch.
 * A power switch cannot signal the firmware. Commit after two silent seconds;
 * no erase while playing or sustaining voices. CRC and alternating slots are st_save's. */
#define DR_SESSION_MAGIC 0x32535244u
typedef struct {
 uint32_t magic,id;int16_t p[P_COUNT],g[G_COUNT];drift_pattern_t pattern;
 drift_global_t global;int8_t octave;uint8_t page,dirty,pattern_dirty,step,micro,usb_host;
} drift_session_t;
_Static_assert(sizeof(drift_session_t)<=ST_PAYLOAD_MAX,"session fits A/B object");
static uint8_t drift_host_mode(void){
#if FELUCCA_USB_HOST
 return usb_host_active()!=0;
#else
 return 0;
#endif
}
static uint32_t drift_session_sig(void){
 uint32_t h=2166136261u,id=drift_id();uint8_t host=drift_host_mode();
 h=as_mix(h,&id,sizeof id);h=as_mix(h,trk[0].p,sizeof trk[0].p);h=as_mix(h,song.g,sizeof song.g);
 h=as_mix(h,&dr_pattern,sizeof dr_pattern);h=as_mix(h,&dr_global,sizeof dr_global);
 h=as_mix(h,&song.octave,sizeof song.octave);h=as_mix(h,&drift_page,1);h=as_mix(h,&drift_dirty,1);h=as_mix(h,&dr_pattern_dirty,1);h=as_mix(h,&dr_step,1);h=as_mix(h,&dr_micro,1);return as_mix(h,&host,1);
}
static uint8_t dr_session_suspended;
static int drift_session_invalidate(void){
#if FELUCCA_FLASH
 uint32_t zero=0;if(!dr_session_suspended&&st_save(OBJ_AUTOSAVE,&zero,sizeof zero))return 1;
#endif
 dr_session_suspended=1;return 0;
}
static void drift_session_poll(void){
#if FELUCCA_FLASH
 if(dr_session_suspended||!flash_ok||fm1_ms-as.poll<250u)return;as.poll=fm1_ms;
 uint32_t sig=drift_session_sig();
 if(sig!=as.seen||!autosave_quiet()||name_on()||drift_dialog){as.seen=sig;as.t=fm1_ms;return;}
 if(sig==as.saved||fm1_ms-as.t<2000u||(as.wrote&&fm1_ms-as.last<(as.err?30000u:2000u)))return;
 drift_session_t *s=(drift_session_t*)proj_wire.raw;proj_wire_gen++;memset(s,0,sizeof *s);
 s->magic=DR_SESSION_MAGIC;s->id=drift_id();memcpy(s->p,trk[0].p,sizeof s->p);memcpy(s->g,song.g,sizeof s->g);
 s->pattern=dr_pattern;s->global=dr_global;s->octave=song.octave;s->page=drift_page;s->dirty=drift_dirty;s->pattern_dirty=dr_pattern_dirty;s->step=dr_step;s->micro=dr_micro;s->usb_host=drift_host_mode();
 as.last=fm1_ms;as.wrote=1;as.err=st_save(OBJ_AUTOSAVE,s,sizeof *s)!=0;
 if(!as.err){as.saved=sig;as.writes++;}
#endif
}
static int drift_session_boot(int allowed){
 int restored=0;
#if FELUCCA_FLASH
 if(flash_ok&&allowed){
 drift_session_t s;int n=st_load(OBJ_AUTOSAVE,&s,sizeof s);
 if(n==sizeof s&&s.magic==DR_SESSION_MAGIC&&s.page<=D_CONNECT&&s.octave>=-3&&s.octave<=3&&s.step<64&&s.micro<16&&s.usb_host<=1&&drift_pattern_valid(&s.pattern)){
  uint32_t id=s.id;if(id>=256){if(id>=256+UP_SLOTS||!up_used(id-256))id=0;}else if(id>=ENG_ANALOG.npresets)id=0;
  drift_load(id);
  for(uint32_t i=0;i<P_COUNT;i++)trk[0].p[i]=(int16_t)param_fit(param_desc_of(0,i),s.p[i]);
  for(uint32_t i=0;i<G_COUNT;i++)song.g[i]=(int16_t)param_fit(&GP[i],s.g[i]);
  dr_global=s.global;dr_global.bpm_patch&=1;dr_global.scale_patch&=1;dr_global.overlay&=1;dr_global.bpm=clamp(dr_global.bpm,40,240);
  for(uint32_t i=0;i<4;i++){const param_desc_t *d=drift_desc(DR_SCALE_IDS[i]);dr_global.scale[i]=param_fit(d,dr_global.scale[i]);dr_global.patch_scale[i]=param_fit(d,dr_global.patch_scale[i]);}
  drift_global_apply();dr_pattern=s.pattern;memset(dr_born,0,sizeof dr_born);memset(dr_pending,0,sizeof dr_pending);
  song.octave=s.octave;drift_page=s.page;drift_dirty=s.dirty!=0;dr_pattern_dirty=s.pattern_dirty!=0;dr_step=s.step;dr_micro=s.micro;dr_edit=drift_page==D_SEQ1&&trk[0].p[P_DMODE]==1;
  drift_list_build();drift_select_id(id);panic_req=15;ui.force=1;
#if FELUCCA_USB_HOST
  usb_host_switch(s.usb_host);
#endif
  restored=1;
 }
 }
#else
 (void)allowed;
#endif
 as.saved=as.seen=drift_session_sig();as.t=fm1_ms;return restored;
}
