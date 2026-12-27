#include "../game/ov002_duel.h"

struct Card { unsigned id:13; unsigned rest:19; };
struct Entry { struct Card card; u16 priority; u16 pad; u16 active; u16 node; int value; unsigned flags; };
struct View { char pad[48]; struct Entry first; char gap[80]; struct Entry back; };
struct Node { u16 key; u16 kind:4; u16 rest:12; u16 value; u16 next; };

extern struct Node data_ov002_022d0570[];
extern unsigned int Card_GetType(int id);
extern int Ov002_GetSpellImmunityMask(int self, int idx);
extern int Ov002_GetTrapImmunityMask(int self, int idx);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_IsCardActiveAt(int player,int slot,int id);
extern int Ov002_SlotHasEffectValue(int side,int slot,int effectId,int value);
extern int Ov002_GetSlotType(int player, int slot);
int Ov002_GetSlotTypeExceptSerial(int player,int slot,int exclude) {
 int i,side;
 int max,result;
 max=0;
 int id=data_ov002_022cf08c.players[player&1].slots[slot].card.id;
 int mask=Ov002_GetSpellImmunityMask(player,slot);
 int mask2=Ov002_GetTrapImmunityMask(player,slot);

 int blocked;
 struct View *p;

 if(id==0) return 0;
 result=Card_GetType(id);
 if(slot>=5) return (u16)result;
 if(data_ov002_022cf08c.players[player&1].slots[slot].active==0) return (u16)result;
 if(id==0x19ed) {
  int pair=Ov002_GetEquippedSlot(player,slot);
  if(pair!=0xffff) return Ov002_GetSlotType((u8)pair,(u8)((u16)pair>>8));
 }
 for(side=0;side<2;side++) {
  p=(struct View *)&data_ov002_022cf08c.players[side&1];
  i=0;
  blocked=mask2 & ((player!=side)+1);
  for(;i<5;i++) {
   if(Ov002_IsCardActiveAt(side,i,0x12a1) && Ov002_SlotHasEffectValue(side,i,0x12a1,player)) {
    if(p->first.priority>max && exclude!=p->first.priority) {max=p->first.priority;result=10;}
   }
   if(blocked<=0 && Ov002_IsCardActiveAt(side,i+5,0x1357)) {
    if(p->back.priority>max && exclude!=p->back.priority && p->back.value!=0) {max=p->back.priority;result=p->back.value;}
   }
   p=(struct View *)((char *)p+20);
  }
 }
 side=data_ov002_022cf08c.players[player&1].slots[slot].chain;
 if(side) do {
  struct Node *n=&data_ov002_022d0570[side];
  int key=n->key;
  int kind=n->kind;
  int owner=(u8)key;
  int pos=(u8)(key>>8);
  side=n->next;
  switch(kind) {
  case 1: case 2: case 3: case 4:
   switch(key) { case 0x15ae: if(n->value>max) {max=n->value;result=1;} break; }
   break;
  case 5:
   switch(key) {
   case 0x1602: case 0x1608:
    if(max==0) {
     result=(u8)(n->value>>8);
     side=data_ov002_022d0570[data_ov002_022d0570[side].next].next;
    }
    break;
   case 0x1472:
    if(max==0) switch(id) {
    case 0x1472:result=20;break;
    case 0x1636:result=14;break;
    case 0x172f:result=2;break;
    case 0x1809:case 0x1aca:result=7;break;
    }
    break;
   }
   break;
  case 10: {
   {
    int other=data_ov002_022cf08c.players[owner&1].slots[pos].card.id;
    if(other && ((data_ov002_022cf08c.players[owner&1].slots[pos].active & ~((data_ov002_022cf08c.players[owner&1].slots[pos].flags>>6)&1)) & ~(((data_ov002_022cf08c.players[owner&1].slots[pos].flags>>1)|(data_ov002_022cf08c.players[owner&1].slots[pos].flags>>2))&1)) && data_ov002_022cf08c.players[owner&1].slots[pos].serial>max && exclude!=data_ov002_022cf08c.players[owner&1].slots[pos].serial) {
     switch(Card_GetType(other)) {
     case 0x17:
      if((mask2 & ((player!=owner)+1))<=0) break;
      continue;
     default:
      if((mask & ((player!=owner)+1))>0) continue;
      break;
     }
     if(other==0x149f) {max=data_ov002_022cf08c.players[owner&1].slots[pos].serial;result=1;}
    }
   }
   break;
  }
  }
 } while(side);
 return (u16)result;
}
