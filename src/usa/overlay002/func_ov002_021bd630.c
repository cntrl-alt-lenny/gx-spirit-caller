#include "../game/ov002_duel.h"

extern int func_ov002_021c1c48(int a, int b, int c);
extern int func_ov002_021ba024(int a, int b, int c);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
int func_ov002_021bd630(int a, int b) {
 int i, j;
 if (data_ov002_022cf08c.players[a & 1].slots[b].card.id == 0) return 0;
 for (i=0; i<2; i++) {
  if (func_ov002_021c1c48(a,b,a != i) == 0) {
   Ov002Player *p = &data_ov002_022cf08c.players[i & 1];
   for (j=5; j<10; j++) {
    if (p->slots[j].card.id == 0x1368) {
     u32 f = p->slots[j].flags;
     u32 w = p->slots[j].active;
     if ((w & ~((f >> 6)&1)) & ~(((f >> 1)|(f >> 2))&1)) {
      if (func_ov002_021ba024(a,b,p->slots[j].counter)) {
       Ov002CardWord *c = &data_ov002_022cf08c.players[a & 1].slots[b].card;
       if (func_ov002_021b3ef8(i,j,0x1368,c->player+c->index*2) == 0) return 1;
      }
     }
    }
   }
  }
 }
 return 0;
}
