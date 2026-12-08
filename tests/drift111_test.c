/* SPDX-License-Identifier: GPL-3.0-only */
#include "../web/emu/felucca_web.c"
#include <assert.h>
static void tick(void){for(int i=0;i<40;i++)web_render(128);}
static void shot(const char *path){FILE*f=fopen(path,"wb");assert(f);fprintf(f,"P6\n240 240\n255\n");for(int i=0;i<240*240;i++){uint16_t c=web_fb[i];c=(c>>8)|(c<<8);unsigned char b[3]={(c>>11)*255/31,((c>>5)&63)*255/63,(c&31)*255/31};fwrite(b,1,3,f);}fclose(f);}
int main(void){
 web_nor_erase();web_boot();for(int i=0;i<400;i++)web_render(128);
 drift_page=D_OSC;web_enc(EN_K1,999);tick();assert(trk[0].p[P_E0]==15);web_enc(EN_K1,-1);tick();assert(trk[0].p[P_E0]==14);
 drift_page=D_LFO;web_enc(EN_K1,-999);tick();assert(trk[0].p[P_LRATE]==-32);assert(drift_lfo_inc(-32)<drift_lfo_inc(0)/8);for(int i=-31;i<128;i++)assert(drift_lfo_inc(i)>drift_lfo_inc(i-1));
 web_enc(EN_K3,999);tick();assert(trk[0].p[P_DDEST]==D_LFO_LOWPASS);web_enc(EN_K4,80);tick();assert(!up_store(0,"SLOW FILTER"));drift_load(256);assert(trk[0].p[P_LRATE]==-32&&trk[0].p[P_DDEST]==D_LFO_LOWPASS);
 drift_page=D_GLOBAL;web_enc(EN_K4,1);tick();assert(dr_global.overlay);shot("build/overlay111.ppm");
 drift_page=D_LFO;web_enc(EN_K1,1);tick();assert(!strcmp(dr_overlay_value,"175s"));assert(dr_overlay_until>fm1_ms);shot("build/lfo111.ppm");
 for(int i=0;i<400;i++)web_render(128);assert((int32_t)(dr_overlay_until-fm1_ms)<0);
 drift_page=D_GLOBAL;web_enc(EN_K4,-1);tick();assert(!dr_global.overlay);drift_page=D_FX;ui.force=1;tick();assert(web_fb[196*240+17]==0);shot("build/fx111.ppm");
 drift_load(256);trk[0].p[P_E0]=15;trk[0].p[P_DRHYTHM]=999;trk[0].p[P_DR4]=231;trk[0].p[P_DMODE]=1;drift_page=D_SEQ1;song.octave=-2;dr_global.overlay=1;dr_global.bpm_patch=1;dr_global.scale_patch=1;dr_global.patch_scale[0]=5;drift_global_apply();dr_step=18;dr_micro=11;drift_event_add(299,24,65,90,0);drift_dirty=1;
 memset(trk[0].v,0,sizeof trk[0].v);song.playing=0;transport_req=0;fm1_in.notes=fm1_in.buttons=0;
 uint32_t writes=as.writes;fm1_ms+=300;autosave_poll();fm1_ms+=2200;autosave_poll();assert(as.writes==writes+1);
 uint32_t expected=drift_session_sig();drift_init();assert(drift_session_boot(1));assert(drift_session_sig()==expected);assert(trk[0].p[P_E0]==15&&trk[0].p[P_DRHYTHM]==999&&song.g[G_BPM]==231);assert(dr_pattern.count==1&&dr_pattern.e[0].at==299&&dr_step==18&&dr_micro==11&&song.octave==-2&&dr_global.overlay);
 fm1_ms+=3000;autosave_poll();assert(as.writes==writes+1);trk[0].p[P_E4]--;song.playing=1;fm1_ms+=3000;autosave_poll();fm1_ms+=3000;autosave_poll();assert(as.writes==writes+1);song.playing=0;
 fm1_ms+=3000;autosave_poll();fm1_ms+=3000;autosave_poll();assert(as.writes==writes+2);
 st_hdr_t h;int copy=st_current(OBJ_AUTOSAVE,&h);assert(copy>=0);web_nor()[st_sector(OBJ_AUTOSAVE,copy)+ST_PAYLOAD_OFF]^=1;
 drift_init();assert(drift_session_boot(1));assert(drift_session_sig()==expected); /* torn newest copy falls back to prior complete state */
 assert(!drift_session_invalidate());assert(!drift_session_boot(1));
 puts("PASS OSC1 VEIL/REED, 180-second monotonic LFO and saved LOWPASS target; overlay toggle/value/expiry; removed bar baselines; session parameters, patch ID, scale/tempo, octave, page, dirty edits and pattern restoration; no idle rewrites or writes during playback; backup invalidates old session.");
}
