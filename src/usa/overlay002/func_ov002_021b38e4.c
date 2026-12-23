#include "../game/ov002_duel.h"

extern int func_0202e2ec(int unused0);
u16 func_ov002_021b38e4(int a, int b, int c) {
 u16 v=data_ov002_022cf08c.players[a&1].slots[b].chain;
 if(v!=0) {
 do {
  Ov002Node *e = &data_ov002_022cf08c.nodes[v];
  u16 next=e->next;
  switch(e->kind) {
  case 10: case 11: {
   int val=e->pair;
   u8 lo=val;
   u8 hi=val>>8;
   if(func_0202e2ec(data_ov002_022cf08c.players[lo&1].slots[hi].card.id)) {
    if(c) {
     u32 fl=data_ov002_022cf08c.players[lo&1].slots[hi].flags;
     u32 h=data_ov002_022cf08c.players[lo&1].slots[hi].active;
     if(!((h & ~((fl>>6)&1)) & ~(((fl>>1)|(fl>>2))&1))) { v=next; continue; }
    }
    return val;
   }
   break;
  }
  }
  v=next;
 } while(v!=0);
 }
 return 0xffff;
}
