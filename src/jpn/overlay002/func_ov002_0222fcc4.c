#include "../game/ov002_duel.h"

typedef struct Card {
 u16 id; u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1;
 u16 unused4:5; u16 active:1; u16 unused5:10; u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15;
} Card;
struct State { char pad[0x5a8]; int phase; };
extern struct State data_ov002_022ce1a8;

extern unsigned int func_0202b854(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca4dc(int arg0);
extern int func_ov002_021df728(Card *card, int side, int amount);
extern void func_ov002_0226ae48(int arg0, int arg1, int arg2);
int func_ov002_0222fcc4(Card *card) {
 switch(data_ov002_022ce1a8.phase) {
 case 0x80: {
  int side=1-card->side;
  if(data_ov002_022cf08c.players[side&1].handCount==0) return 0;
  func_ov002_0226ae48(side,1,1);
  return 0x7f;
 }
 case 0x7f:
  if(func_ov002_021ca4dc(data_ov002_022cf08c.replyValues[0])!=0) {
   int id=data_ov002_022cf08c.records[data_ov002_022cf08c.replyValues[0]].id;
   if(func_0202e1e0(id)!=0) {
    func_ov002_021df728(card,1-card->side,func_0202b854(id)*100);
   }
  }
  return 0;
 default: return 0;
 }
}
