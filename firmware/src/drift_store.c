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
