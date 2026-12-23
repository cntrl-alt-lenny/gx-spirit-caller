#include "game/ov002_duel.h"

extern void func_ov002_021b1d84(int index);
extern void func_ov002_021b20cc(int idx, u16 id, int flag);
void func_ov002_021b27f8(void) {
 int i, p, j, k;
 Ov002Node *n = &data_ov002_022cf16c.nodes[1]; for (i=1;i<256;i++,n++) {
  switch(n->kind) {
  case 1: case 2:
   if(n->unk2) n->unk2=(u16)(n->unk2-1);
   else func_ov002_021b1d84(i);
   break;
  case 7:
   switch(data_ov002_022cf16c.players[(u8)n->pair & 1].slots[(u8)(n->pair>>8)].card.id) {
   case 0x175d:
    if(data_ov002_022cf16c.turnCount>n->value) func_ov002_021b1d84(i);
    break;
   }
   break;
  }
 }
 for(p=0;p<2;p++) {
  for(j=5;j<=10;j++) {
   if(data_ov002_022cf16c.players[p&1].slots[j].card.id==0x1390) {
    Ov002Player *op = &data_ov002_022cf16c.players[(1-data_ov002_022cf16c.turnPlayer)&1];
    for(k=5;k<=10;k++) {
     if(op->slots[k].card.id) {
      func_ov002_021b20cc(op->slots[k].chain,(u8)p|((u8)j<<8),1);
     }
    }
   }
  }
 }
}
