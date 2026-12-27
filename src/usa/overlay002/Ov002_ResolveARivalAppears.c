#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct node { u16 id; u16 side:1; u16 rest:15; u16 pad[4]; u16 result; };
struct Node;
extern struct { char pad[0x5a8]; int mode; } data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetOwnListableHandAction(int, int, int);
extern void Ov002_ShowPrompt(int player, int text);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int,int,int));
int Ov002_ResolveARivalAppears(struct node *self) {
 int v, lo, hi;
 switch (data_ov002_022ce1a8.mode) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
   v=Ov002_GetTargetSlot(self,0);
   lo=v & 0xff;
   hi=((u16)v >> 8) & 0xff;
   if (Ov002_EffectStillFitsSlot((int)self,lo,hi)) {
    self->result=Ov002_GetSlotLevel(lo,hi);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  if (data_ov002_022cd664[self->side]==1) {
   Ov002_AiPickTarget(self->side,self->id,Ov002_GetOwnListableHandAction);
  } else {
   Ov002_ShowPrompt(self->side,MSG_SUMMON_FROM_HAND);
   func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
  }
  return 0x7e;
 case 0x7e:
  if (!Ov002_IsTargetPicked()) return 0x7f;
  func_ov002_0227acc8(self->side,&data_ov002_022cf08c.players[self->side & 1].hand[data_ov002_022cf08c.selectedIndex],1,self->id << 16);
  return 0;
 }
 return 0;
}
