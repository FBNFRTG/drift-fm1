/* SPDX-License-Identifier: GPL-3.0-only */
#include "../web/emu/felucca_web.c"
#include <assert.h>
static void tick(void){for(int i=0;i<30;i++)web_render(128);}
int main(void){
 web_nor_erase();web_boot();for(int i=0;i<400;i++)web_render(128);
 drift_page=D_GLOBAL;web_enc(EN_SELECT,1);tick();assert(drift_page==D_CONNECT);
 int16_t before[sizeof trk[0].p/sizeof trk[0].p[0]];memcpy(before,trk[0].p,sizeof before);
 web_enc(EN_K1,1);tick();assert(!memcmp(before,trk[0].p,sizeof before));
 ui.force=1;tick();FILE *f=fopen("build/connections110.ppm","wb");assert(f);fprintf(f,"P6\n240 240\n255\n");for(int i=0;i<240*240;i++){uint16_t c=web_fb[i];c=(c>>8)|(c<<8);unsigned char b[3]={(c>>11)*255/31,((c>>5)&63)*255/63,(c&31)*255/31};fwrite(b,1,3,f);}fclose(f);
 web_enc(EN_SELECT,-1);tick();assert(drift_page==D_GLOBAL);
 trk[0].p[P_AMODE]=0;web_midi(0x90,60,100);tick();assert(midi_owners[0]);
 web_midi(0xb0,64,127);tick();midi_usb_lost=1;tick();assert(!midi_usb_lost&&!midi_owners[0]&&!trk[0].nheld);
 puts("PASS connections navigation, read-only host control in webplayer, USB session loss releases MIDI owners and held notes.");
}
