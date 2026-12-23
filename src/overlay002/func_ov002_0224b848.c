#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern int func_0202b980(int id);
extern int func_0202e234(int x);
extern int func_ov002_021b3fd8(int a,int b,int c,int d);
extern int func_ov002_021ca440(int a,int b);
extern void func_ov002_02253458(int a,int b,int c);

void func_ov002_0224b848(int player,int card) {
 int side=player&1;
 unsigned i=0;
 int id;
 Ov002CardWord *p;
 if (data_ov002_022cf16c.players[side].deckCount>i) {
  p=data_ov002_022cf16c.players[side].deck;
  do {
   id=p->id;
   if (func_0202e234(id)!=0 && func_0202b980(id)<=0x7d0 && func_0202b878(id)==func_0202b878(card) && func_ov002_021ca440(player,id)!=0) {
    if (func_ov002_021b3fd8(player,11,0x12a1,p->index*2+p->player)==0) {
     func_ov002_02253458(player,13,i);
    }
   }
   i++;
   p++;
  } while(i<data_ov002_022cf16c.players[side].deckCount);
 }
}
