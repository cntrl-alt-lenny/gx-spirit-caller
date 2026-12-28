#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

/* An Ov002Effect: masks and count are its first three targets. */
struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad[2]; u16 masks[2]; u16 count; };

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(void *effect, Ov002SlotTest test);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowTargetSlot(int player, int area);
int Ov002_ResolveDestroyAgainByGraveIncrease(struct Self *self) {
 char buf[256];
 switch (EFFECTS.resolveResult) {
 case 0x80:
  EFFECTS.targetIndex = gOv002_Duel.players[0].graveCount + gOv002_Duel.players[1].graveCount;
  Ov002_DestroySlots((Ov002Effect *)self,Ov002_GetFittingSlots(self));
  Ov002_AddPlayerEffect(self->player, self->id, 1, 0);
  return 0x7f;
 case 0x7f:
  { int a = gOv002_Duel.players[0].graveCount; int b = gOv002_Duel.players[1].graveCount; EFFECTS.targetIndex = (a + b) - EFFECTS.targetIndex; }
  self->masks[0] = self->masks[1] = 0;
  self->count = 1;
  if (EFFECTS.targetIndex <= 0) return 0;
  if (Ov002_CountFittingSlots(self) == 0) return 0;
  Ov002_FormatDialogNumber(buf, (const char *)MSG_DESTROY_CARD, EFFECTS.targetIndex);
  Ov002_ShowPrompt(self->player, (int)buf);
  return 0x7e;
 case 0x7e:
  if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) return 0x7c;
  Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectFitsUnmarkedSlot);
  return 0x7d;
 case 0x7d:
  if (Ov002_IsTargetPicked()) {
   int player = gOv002_Duel.selectedPlayer;
   int shift = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
   self->masks[player] |= 1 << shift;
   Ov002_QueueShowTargetSlot(player, shift);
   if (--EFFECTS.targetIndex) return 0x7e;
   return 0x7c;
  }
  return 0x7e;
 case 0x7c:
  Ov002_DestroySlots((Ov002Effect *)self,self->masks[0] | (self->masks[1] << 16));
  return 0;
 }
 return 0;
}
