#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern int func_0202b92c(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021b3ef8(int a,int b,int c,int d);
extern int func_ov002_021ca360(int a,int b);
extern void func_ov002_02253370(int a,int b,int c);

void func_ov002_0224b760(int player,int card) {
 int side=player&1;
 unsigned i=0;
 int id;
 Ov002CardWord *p;
 if (data_ov002_022cf08c.players[side].deckCount>i) {
  p=data_ov002_022cf08c.players[side].deck;
  do {
   id=p->id;
   if (func_0202e1e0(id)!=0 && func_0202b92c(id)<=0x7d0 && func_0202b824(id)==func_0202b824(card) && func_ov002_021ca360(player,id)!=0) {
    if (func_ov002_021b3ef8(player,11,0x12a1,p->index*2+p->player)==0) {
     func_ov002_02253370(player,13,i);
    }
   }
   i++;
   p++;
  } while(i<data_ov002_022cf08c.players[side].deckCount);
 }
}
