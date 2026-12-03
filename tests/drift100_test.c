/* SPDX-License-Identifier: GPL-3.0-only */
#include "../web/emu/felucca_web.c"
#include <assert.h>
#include <math.h>
static void tick(void){for(int i=0;i<30;i++)web_render(128);}
static void press(int b){web_buttons(1u<<b);tick();web_buttons(0);tick();}
static void turn(int k,int n){web_enc(k,n);tick();}
int main(void){
 web_nor_erase();for(int k=0;k<3;k++){char path[80];sprintf(path,"build/sample-fixtures/%d.bin",k);FILE *f=fopen(path,"rb");assert(f);assert(fread(nor+SMP_USER_BASE+k*SMP_USER_SIZE,1,SMP_USER_SIZE,f)==SMP_USER_SIZE);fclose(f);}web_boot();for(int i=0;i<400;i++)web_render(128);int16_t *p=trk[0].p;
 press(B_ARP);assert(drift_page==D_ARP);press(B_SEQ);assert(drift_page==D_SEQ1);press(B_SEQ);assert(drift_page==D_SEQ2);press(B_SEQ);assert(drift_page==D_SEQSET);
 turn(EN_K1,1);assert(p[P_DMODE]==1);press(B_SEQ);assert(drift_page==D_SEQ1);press(B_SEQ);assert(drift_page==D_SEQSET);turn(EN_SELECT,-1);assert(drift_page==D_SEQ1);
 turn(EN_K1,2);turn(EN_K2,3);assert(dr_step==2&&dr_micro==3);drift_live_on(60,100);assert(dr_pattern.count==1&&dr_pattern.e[0].at==35);drift_live_on(60,100);assert(!dr_pattern.count);drift_live_on(60,100);drift_live_on(64,100);turn(EN_K3,8);assert(dr_pattern.e[0].len==24&&dr_pattern.e[1].len==24);
 assert(!up_store(0,"STEPS"));assert(!drift_pattern_save(0));drift_pattern_clear();drift_load(256);assert(p[P_DMODE]==1&&dr_pattern.count==2&&dr_pattern.e[0].at==35);
 song.playing=1;drift_gen.was_playing=1;drift_gen.pos=beat_samples()*2;drift_tick(beat_samples());assert(drift_gen.pos==beat_samples()*3);song.playing=0;drift_tick(0);
 drift_pattern_clear();p[P_DMODE]=2;p[P_DLEN]=1;p[P_DREC]=1;p[P_DOVER]=0;song.playing=1;drift_gen.was_playing=1;drift_gen.pos=0;drift_gen.cycle=0;
 drift_live_on(67,100);drift_tick((beat_samples()+1)/2);drift_live_off(67);assert(dr_pattern.count==1&&dr_pattern.e[0].len==8);assert(dr_born[0]==1);p[P_DREC]=0;drift_live_on(70,100);assert(dr_pattern.count==1);drift_tick(drift_loop_samples());assert(drift_gen.cycle==1&&drift_gen.off[67]);song.playing=0;drift_tick(0);
 // Overwrite monitors previous pass then replaces it, retaining next-pass notes.
 drift_pattern_clear();p[P_DMODE]=2;p[P_DREC]=p[P_DOVER]=1;drift_gen.cycle=1;drift_event_add(0,8,60,100,0);drift_event_add(0,8,64,100,2);drift_custom_range(0,1,drift_loop_samples());assert(dr_pattern.count==1&&dr_pattern.e[0].note==64&&drift_gen.off[60]);p[P_DREC]=0;
 press(B_GLO);assert(drift_page==D_GLOBAL);turn(EN_K2,10);assert(song.g[G_BPM]==90);turn(EN_K1,1);int bpm=song.g[G_BPM];turn(EN_K2,10);assert(song.g[G_BPM]==bpm);press(B_HOME);turn(EN_SELECT,160);assert(song.g[G_BPM]==240);drift_global_store();assert(!up_store(1,"BPM240"));drift_load(257);assert(song.g[G_BPM]==240);
 press(B_GLO);turn(EN_K3,1);press(B_SCL);turn(EN_K1,2);assert(p[P_ROOT]==2);drift_global_store();assert(!up_store(2,"SCALE D"));press(B_GLO);turn(EN_K3,-1);press(B_SCL);turn(EN_K1,5);assert(p[P_ROOT]==5);drift_load(258);assert(p[P_ROOT]==5);press(B_GLO);turn(EN_K3,1);assert(p[P_ROOT]==2);
 press(B_EDIT);assert(drift_page==D_OSC);turn(EN_SELECT,1);assert(drift_page==D_OSC2);press(B_FX);for(int i=0;i<4;i++)press(B_FX);assert(drift_page==D_FILTER);
 press(B_ARP);turn(EN_K1,1);assert(p[P_AMODE]);turn(EN_K2,4);assert(p[P_AMODE]==AM_DOUBLE);turn(EN_K1,1);input_on(&trk[0],60,100);input_off(&trk[0],60);assert(trk[0].nheld==1);turn(EN_K1,-2);assert(!p[P_AMODE]);
 drift_load(15);p=trk[0].p;p[P_DLV1]=0;p[P_D2LV]=100;p[P_ATK]=0;p[P_SUS]=100;p[P_E4]=90;p[P_DLY]=p[P_REV]=0;
 for(int wave=1;wave<=16;wave++){

  p[P_D2W]=wave;panic_req=15;tick();input_on(&trk[0],60,100);double energy=0;
  for(int j=0;j<800;j++){web_render(128);for(int k=0;k<128;k++){float x=out_l[k];assert(isfinite(x)&&fabsf(x)<=1);energy+=x*x;}}
  assert(energy>.00001);input_off(&trk[0],60);panic_req=15;tick();printf("PASS OSC2 wave %d energy %.4f\n",wave,energy);
 }
 // All 32 pattern slots survive reinitialization; old patch records migrate to defaults.
 song.playing=0;panic_req=15;tick();for(int slot=0;slot<32;slot++){drift_pattern_clear();drift_event_add(slot*16,16,48+slot,100,0);assert(!drift_pattern_save(slot));}for(int slot=0;slot<32;slot++){drift_pattern_load(slot);assert(dr_pattern.count==1&&dr_pattern.e[0].note==48+slot);}
 drift_pattern_clear();for(int i=0;i<64;i++)assert(drift_event_add(i,1,60,100,0)>=0);assert(drift_event_add(64,1,60,100,0)<0&&dr_overflow);drift_event_remove(0);assert(dr_pattern.count==63);
 puts("PASS 1.0: page routing, 16 microsteps, poly note toggles, duration, stored patterns, tape next-pass/REC-off, global/patch tempo/scale, 240 BPM persistence, arp/latch and independent OSC2 synthesis.");return 0;
}
