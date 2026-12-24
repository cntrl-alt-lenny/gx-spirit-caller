#include "../game/ov002_duel.h"

typedef struct {
 u16 id;
 u16 side:1, zone:5, tag:6, mode:2, flip:1, rest:1;
 u16 low:6, index:9, high:1;
 u16 unused;
 int a,b,c,d;
} Card;

extern int data_ov002_022cd65c[];

extern int Card_IsMonster(int x);
extern int func_02031538(int x);
extern int Ov002_IsSlotProhibited(int a,int b);
extern int Ov002_CanChangeBattlePosition(int a,int b);
extern int Ov002_CanFlipSummon(int a,int b);
extern int func_ov002_021bdd00(int a,int b);
extern int func_ov002_021be1f8(int a,int b,int c);
extern int func_ov002_021fc0b0(Card *self, Card *other);
extern int func_ov002_02257454(u16 id);
int func_ov002_022588d8(u16 card,int player,int slot) {
 Ov002Slot *entry = &data_ov002_022cf08c.players[player & 1].slots[slot];
 int result=0;
 if(slot>4) return result;
 if(player == (data_ov002_022cd65c[1]^1)) {
  if(Card_IsMonster(card) && entry->active && func_02031538(card)) {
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
 switch(data_ov002_022cf08c.phase) {
 case 2: case 4:
  if(Ov002_IsSlotProhibited(player,slot)) {
   if(player==data_ov002_022cd65c[1]) data_ov002_022cf08c.unk1d80=0x10;
  } else if(Ov002_CanChangeBattlePosition(player,slot)) {
   if(entry->active) {
    if(entry->value) result|=0x100; else result|=0x200;
   } else {
    if(!entry->value) result|=0x200;
    if(Ov002_CanFlipSummon(player,slot)) result|=0x20;
   }
  }
  break;
 case 3:
  if(!func_ov002_021bdd00(player,slot)) {
   data_ov002_022cf08c.unk1d80=7;
   if(func_ov002_021be1f8(player,slot,1)) result|=1;
  } else data_ov002_022cf08c.unk1d80=8;
  break;
 }
 if(data_ov002_022cf08c.players[player & 1].slots[slot].active && Card_IsMonster(card) && func_ov002_02257454(card)) {
  Card q={0};
  q.id=card;
  q.side=(u16)player;
  q.zone=(u16)slot;
  q.tag=0;
  q.mode=3;
  q.index=(u16)(data_ov002_022cf08c.players[player & 1].slots[slot].card.index*2+data_ov002_022cf08c.players[player & 1].slots[slot].card.player);
  data_ov002_022cf08c.unk1d80=4;
  if(func_ov002_021fc0b0(&q,0)) result|=8;
 }
 return result;
}
