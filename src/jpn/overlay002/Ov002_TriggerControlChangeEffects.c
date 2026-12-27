#include "../game/ov002_duel.h"

struct Node { u16 pair:16; u16 kind:4; u16 rest:12; u16 pad; u16 next; };

extern struct Node data_ov002_022d0570[];
extern int Ov002_GetSlotCardId(int player,int slot);
extern void func_ov002_021d9054(int arg0,int arg1,int arg2);
extern void Ov002_QueueSetSlotCounter(int player,int slot,int value);
extern int Ov002_TryTriggerEffect(int trigger,int copy,int value);
void Ov002_TriggerControlChangeEffects(int a,int b) {
 int player=a&255;
 int slot=(a>>8)&255;
 int side=b&255;
 int dest=(b>>8)&255;
 int current;
 int id;
 Ov002Slot *card;
 if(player==side) return;
 if(data_ov002_022cf08c.players[player&1].slots[slot].active==0) return;
 current=data_ov002_022cf08c.players[player&1].slots[slot].chain;
 while(current!=0) {
  int pair=data_ov002_022d0570[current].pair;
  int lo=pair&255;
  int kind=data_ov002_022d0570[current].kind;
  int hi=(pair>>8)&255;
  current=data_ov002_022d0570[current].next;
  if(kind==10) {
   int cardId=data_ov002_022cf08c.players[lo&1].slots[hi].card.id;
   switch(cardId) {
   case 0x149d:
    func_ov002_021d9054(lo,hi,0);
    break;
   }
  }
 }
 id=Ov002_GetSlotCardId(player,slot);
 if(id!=0x118a && id!=0x11c9) return;
 if(dest>=5) return;
 if(data_ov002_022cf08c.players[player&1].slots[slot].counter!=0) return;
 card=&data_ov002_022cf08c.players[player&1].slots[slot];
 id=Ov002_GetSlotCardId(player,slot);
 if(Ov002_TryTriggerEffect((((u32)side<<31)&0x80000000)|0x200000|((dest<<16)&0x1f0000)|(u16)id,(u16)(card->card.player+(card->card.index<<1)),0)==0) return;
 Ov002_QueueSetSlotCounter(side,dest,1);
}
