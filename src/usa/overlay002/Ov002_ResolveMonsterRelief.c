#include "../game/ov002_duel.h"

typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int state; int side; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_ReturnSlotToHand(int a, int b, int c);
extern int Ov002_CanActivateSummonFromHandList(S021ff3bc *effect, int context);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveMonsterRelief(S021ff3bc *p, int unused) {
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)p,0,0)) {
   int a,b;
   int pair=Ov002_GetTargetSlot((struct node *)p,0);
   a=(u8)pair;
   b=(u8)((u16)pair >> 8);
   if (Ov002_EffectStillFitsSlot((int)p,a,b)) {
    data_ov002_022ce1a8.side=data_ov002_022cf08c.players[a&1].slots[b].card.player;
    Ov002_ReturnSlotToHand((int)p,a,b);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  p->bit14=(u16)(p->bit0 != data_ov002_022ce1a8.side);
  {
   int result=Ov002_CanActivateSummonFromHandList(p,unused);
   p->bit14=0;
   if (!result) return 0;
  }
  Ov002_RequestChooseHandCard(data_ov002_022ce1a8.side,p->w0);
  return 0x7e;
 case 0x7e:
  func_ov002_0227acc8(data_ov002_022ce1a8.side,&data_ov002_022cf08c.players[data_ov002_022ce1a8.side&1].hand[data_ov002_022cf08c.replyValues[0]],1,p->w0<<16);
  return 0;
 }
 return 0;
}
