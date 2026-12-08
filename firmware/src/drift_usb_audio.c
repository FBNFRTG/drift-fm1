/* SPDX-License-Identifier: GPL-3.0-only */
/* DRIFT mixer Q15 -> USB driver's signed 24-bit I2S format (-6 dBFS ceiling).
 * Kept before speaker-volume compensation and the metronome. */
static void drift_uac_tap(const int32_t *out,uint32_t n){
 int32_t pcm[64];
 while(n){uint32_t frames=n>32u?32u:n;for(uint32_t i=0;i<frames*2u;i++)pcm[i]=out[i]*128;
 uac_tap(pcm,frames);out+=frames*2u;n-=frames;}
}
