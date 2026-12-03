/* SPDX-License-Identifier: GPL-3.0-only */
#include "../web/emu/felucca_web.c"
#include <assert.h>
#define DRIFT_BACKUP_SAVED_ONLY 1
static uint32_t so_w,so_r;
#define SXQ 4096
static void fl_inval(uint32_t off,uint32_t n){}
static void audio_silence(void){}
static int fl_erase4k(uint32_t off,uint32_t *took){*took=0;return st_erase(off);}
static int fl_write(uint32_t off,const void *p,uint32_t n){return st_prog(off,p,n);}
static void ota_wire_send(const uint8_t *p,uint32_t n){}
static int ota_frame_get(const uint8_t **p,uint32_t *n){return 0;}
static void ota_frame_done(void){}
#include "../firmware/src/editor.c"
int main(int argc,char **argv){
 web_nor_erase();web_boot();for(int i=0;i<400;i++)web_render(128);
 drift_load(0);project_capture(&proj_scratch);assert(68+NTRK*(P_COUNT+2+NSTEP*9)+sizeof(proj_scratch.chain)+sizeof(proj_scratch.motion)>PROJ_MIDI_OFF);assert(!proj_pack((project_store_t *)ED_BK_RAW,&proj_scratch));trk[0].p[P_DRHYTHM]=999;assert(!up_store(0,"CHAOS 999"));
 drift_event_add(35,24,60,100,0);assert(!drift_pattern_save(0));
 if(argc>1){
  char line[8192];while(fgets(line,sizeof line,stdin)){
   uint8_t frame[2048]={0x7d,0x46,0x4c};uint32_t n=3;char *p=line;
   while(*p && n<sizeof frame){char *end;unsigned long v=strtoul(p,&end,10);if(end==p)break;frame[n++]=(uint8_t)v;p=end;if(*p==',')p++;}
   ed_n=0;ed_handle(frame,n);printf("[");for(uint32_t i=5;i+1<ed_n;i++)printf("%s%u",i==5?"":",",ed_out[i]);printf("]\n");fflush(stdout);
  }return 0;
 }
 project_capture(&proj_scratch);assert(!proj_pack((project_store_t *)ED_BK_RAW,&proj_scratch));
 assert(!ed_bk_capture());uint32_t len;ed_bk_object(0,&len);assert(len==0);ed_bk_object(6,&len);assert(len==sizeof(up_bank_t));
 for(int id=0;id<ENG_ANALOG.npresets;id++){drift_load(id);for(int chaos=0;chaos<=999;chaos+=111){trk[0].p[P_DRHYTHM]=chaos;assert(!ed_bk_capture());assert(trk[0].p[P_DRHYTHM]==chaos);}}
 ed_begin(ED_BACKUP_LIST);assert(ed_backup_handle(ED_BACKUP_LIST,0,0));assert(ed_out[5]==1&&ed_out[6]==0&&ed_out[7]==13);assert(ed_n==5+3+13*11);
 puts("PASS actual firmware: reproduced legacy layout overflow and CHAOS 999 capture failure; saved-only capture succeeds for every factory patch/CHAOS value, preserves live controls, lists all 13 objects and stored bank.");return 0;
}
