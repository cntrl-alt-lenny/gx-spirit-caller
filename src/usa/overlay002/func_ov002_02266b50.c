#include "../game/ov002_duel.h"

extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
int func_ov002_02266b50(int player) {
 u32 i;
 Ov002CardWord *c;
 u32 packed;
 if(data_ov002_022cf08c.scanIndex != 0) return 1;
 i=0;
 if(data_ov002_022cf08c.players[player&1].graveCount > i) {
  c=data_ov002_022cf08c.players[player & 1].grave;
  packed=(((u32)player<<31)&0x80000000)|0x44e0000;
  do {
   if(c->id==0x1459 && c->used==0)
    func_ov002_021e2fc4(packed | (u16)c->id,(u16)(c->index*2+c->player),0);
   i++;
   c++;
  } while(i<data_ov002_022cf08c.players[player & 1].graveCount);
 }
 data_ov002_022cf08c.scanIndex++;
 return 0;
}
