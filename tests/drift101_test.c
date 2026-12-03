/* SPDX-License-Identifier: GPL-3.0-only */
#include "../web/emu/felucca_web.c"
#include <assert.h>
static void tick(void){for(int i=0;i<30;i++)web_render(128);}
static void turn(int k,int n){web_enc(k,n);tick();}
static void shot(const char *path){FILE *f=fopen(path,"wb");fprintf(f,"P6\n240 240\n255\n");for(int i=0;i<240*240;i++){uint16_t c=web_fb[i];c=(c>>8)|(c<<8);unsigned char b[3]={(c>>11)*255/31,((c>>5)&63)*255/63,(c&31)*255/31};fwrite(b,1,3,f);}fclose(f);}
int main(void){
 web_nor_erase();web_boot();for(int i=0;i<400;i++)web_render(128);tick();int16_t *p=trk[0].p;
 drift_page=D_ARP;turn(EN_K1,1);assert(p[P_AMODE]&&!p[P_AHOLD]);turn(EN_K1,1);assert(p[P_AMODE]&&p[P_AHOLD]);input_on(&trk[0],60,100);input_off(&trk[0],60);assert(trk[0].nheld==1);turn(EN_K1,-1);assert(p[P_AMODE]&&!p[P_AHOLD]&&!trk[0].nheld);turn(EN_K1,-1);assert(!p[P_AMODE]);
 uint32_t last=0;turn(EN_K4,-999);for(int i=0;i<18;i++){uint32_t t=drift_arp_period(p[P_ARATE]);assert(t>last);last=t;if(i<17)turn(EN_K4,1);}
 p[P_ARATE]=12;assert(drift_arp_period(12)==beat_samples()*3/2);p[P_ARATE]=15;assert(drift_arp_period(15)==beat_samples()*2/3);
 turn(EN_K1,2);p[P_ARATE]=10;assert(!up_store(0,"DOTTED ARP"));drift_load(256);assert(p[P_AMODE]&&p[P_AHOLD]&&p[P_ARATE]==10);ui.force=1;tick();shot("build/arp101.ppm");
 p[P_DMODE]=1;p[P_DSTEPS]=32;drift_page=D_SEQ1;drift_pattern_clear();for(int i=0;i<32;i++)drift_event_add(i*16,8,48+i%12,100,0);turn(EN_K1,1);assert(!dr_micro_view);shot("build/steps101.ppm");turn(EN_K2,3);assert(dr_micro_view&&dr_micro==3);shot("build/micro101.ppm");turn(EN_K3,1);assert(!dr_micro_view&&dr_micro==3);turn(EN_K2,1);turn(EN_K4,1);assert(!dr_micro_view);turn(EN_K1,18);assert(dr_step==19&&!dr_micro_view);shot("build/steps17-32.ppm");turn(EN_K2,1);turn(EN_SELECT,1);assert(!dr_micro_view);
 puts("PASS ARP off/on/latch and held-note release, 18 ordered note durations, dotted/triplet ratios, patch persistence, 16-step windows and K2-only microstep view.");
}
