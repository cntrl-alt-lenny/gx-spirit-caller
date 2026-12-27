#include "../game/ov002_duel.h"

typedef struct Card { u16 id; u16 side:1; u16 slot:5; u16 pad1:6; u16 mode:2; u16 pad2:2; u16 indexbits; u16 f6; u32 rest[4]; } Card;
struct Self { u16 id; u16 side:1; u16 rest:15; char pad[8]; u16 kind; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };

extern int Ov002_FitsSlotOwnFaceUpTargetByCardRule(struct Self *effect, int player, int slot);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_FitsSlotEquipTarget(void *effect, int player, int slot);
extern int Card_IsUnion(int id);
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern u16 Ov002_GetTargetSlot(struct node *, int);
int Ov002_FitsSlotFormationUnion(struct Self *self, int player, int idx) {
 switch(self->kind) {
 case 1:
  if(Ov002_FitsSlotOwnFaceUpTargetByCardRule(self,player,idx)!=0) {
   Card card = {0};
   int i;
   Ov002Slot *p;
   card.side=(u16)player;
   card.slot=(u16)idx;
   card.mode=3;
   card.id=Ov002_GetSlotCardId(player,idx);
   p=&data_ov002_022cf08c.players[player&1].slots[idx];
   card.indexbits=(card.indexbits & 0xffff803f) | ((u32)(u16)(p->card.player+(p->card.index<<1)) <<23 >>17);
   for(i=0;i<=4;i++) {
    if(i!=idx && Ov002_FitsSlotEquipTarget(&card,player,i)!=0) return 1;
   }
  }
  break;
 case 2: {
  int id;
  int j,i;
  if(self->side!=player) return 0;
  if(idx<5 || idx>=10) return 0;
  id=data_ov002_022cf08c.players[player&1].slots[idx].card.id;
  if(id==0) return 0;
  if(Card_IsUnion(id)==0) return 0;
  if(func_ov002_021c1e10((Card *)self,player,idx)==0) return 0;
  for(i=0;i<2;i++) {
   for(j=0;j<=4;j++) {
    int kind=Ov002_GetSlotLinkKind(i,j,player,idx);
    switch(kind) { case 10: case 11: return 1; }
   }
  }
  break;
 }
 case 3: {
  int pair=Ov002_GetTargetSlot((struct node *)self,0);
  int side=(unsigned char)pair;
  int slot=(unsigned char)((u16)pair>>8);
  if(player==side && idx!=slot) {
   if(data_ov002_022cf08c.players[player&1].slots[idx].card.id!=0) {
    Card card={0};
    Ov002Slot *p;
    card.side=(u16)side;
    card.slot=(u16)slot;
    card.mode=3;
    card.id=Ov002_GetSlotCardId(side,slot);
    p=&data_ov002_022cf08c.players[side&1].slots[slot];
    card.indexbits=(card.indexbits & 0xffff803f) | ((u32)(u16)(p->card.player+(p->card.index<<1)) <<23 >>17);
    return Ov002_FitsSlotEquipTarget(&card,player,idx);
   }
  }
  break;
 }
 }
 return 0;
}
