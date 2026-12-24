#include "../game/ov002_duel.h"

typedef struct {
 u16 id;
 u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
 u16 low:6, index:9, high:1;
 u16 unused;
 int a,b,c,d;
} Card;

extern int data_ov002_022cd65c[];

extern int Card_GetType(int x);
extern int Card_GetIcon(int x);
extern int Card_IsMonster(int x);
extern int func_02031538(int x);
extern int Ov002_SlotHasEffect(int a,int b,int c);
extern int Ov002_IsSlotProhibited(int a,int b);
extern int func_ov002_021fc0b0(Card *self, Card *other);
extern int func_ov002_021fd494(int side,int slot,u16 id);
extern int func_ov002_021fd578(int side,int slot,u16 id);
extern int func_ov002_02257454(u16 id);
int func_ov002_02258c64(u16 card,int player,int slot) {
 Ov002Slot *entry = &data_ov002_022cf08c.players[player & 1].slots[slot];
 int result=0;
 if(Ov002_IsSlotProhibited(player,slot)) {
  if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0x10;
  return 0;
 }
 if(player == (data_ov002_022cd65c[1]^1)) {
  if(Card_IsMonster(card) == 0 && entry->active && func_02031538(card)) {
   Card q={0};
   q.id=card;
   q.side=(u16)player;
   q.flip=1;
   q.zone=(u16)slot;
   q.tag=0;
   q.mode=3;
   q.index=(u16)(data_ov002_022cf08c.players[player & 1].slots[slot].card.index*2+data_ov002_022cf08c.players[player & 1].slots[slot].card.player);
   data_ov002_022cf08c.unk1d80=4;
   if(func_ov002_021fc0b0(&q,0)) result|=8;
  }
  return result;
 }
 if(entry->active == 0) {
  switch(Card_GetType(card)) {
  case 0x16: {
   int f = 0;
   int ph;
   data_ov002_022cf08c.unk1d80=4;
   if(Card_GetIcon(card)==5) f=1;
   ph = data_ov002_022cf08c.phase;
   if(ph==2 || ph==4) {
    if(data_ov002_022cf08c.turnPlayer == data_ov002_022cd65c[1]) f=1;
   }
   if(ph==1 && card==0x131e) f=1;
   if(f) {
    if(Card_GetIcon(card)==3) data_ov002_022cf08c.unk1d80=10;
    if(func_ov002_021fd578(player,slot,card)) result|=8;
   } else if(ph==3) data_ov002_022cf08c.unk1d80=5;
   break;
  }
  case 0x17:
   data_ov002_022cf08c.unk1d80=4;
   if(func_ov002_021fd578(player,slot,card)) result|=8;
   break;
  }
 } else {
  if(func_ov002_02257454(card)) {
   data_ov002_022cf08c.unk1d80=4;
   if(func_ov002_021fd494(player,slot,card)) result|=8;
  }
 }
 if(Card_IsMonster(card) == 0) {
  if(Ov002_SlotHasEffect(0,0xb,0x1407)) result&=~8;
 }
 return result;
}
