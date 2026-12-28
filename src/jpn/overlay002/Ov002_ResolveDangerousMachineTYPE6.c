#include "game/ov002_choice_ids.h"
#include "../game/ov002_chain.h"

extern void Ov002_ShowPrompt(int player,int text);
extern int Ov002_DestroySlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_DrawCards(int player, int count);
extern int Ov002_FitsSlotDestroyOpposingMonsters(Ov002Effect *effect, int player, int slot);
extern int Ov002_CountSlotsWhere(Ov002Effect *effect, Ov002SlotTest test);
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestDiscard(int player,int count,int monstersOnly,int opposingEffect);
extern void Ov002_RequestDieRoll(int player, int slot);
int Ov002_ResolveDangerousMachineTYPE6(Ov002Effect *self) {
 switch(EFFECTS.resolveResult) {
 case 0x80:
  Ov002_RequestDieRoll(self->player,self->slot);
  return 0x7f;
 case 0x7f:
  switch(gOv002_Duel.replyValues[0]) {
  case 1: Ov002_RequestDiscard(self->player,1,0,0); return 0;
  case 2: Ov002_RequestDiscard(1-self->player,1,0,1); return 0;
  case 3: Ov002_DrawCards(self->player,1); return 0;
  case 4: Ov002_DrawCards(1-self->player,1); return 0;
  case 5: return Ov002_CountSlotsWhere(self,(Ov002SlotTest)Ov002_FitsSlotDestroyOpposingMonsters) ? 0x7e : 0;
  case 6: Ov002_DestroySlot(self,self->player,self->slot); return 0;
  default: return 0;
  }
 case 0x7e:
  Ov002_ShowPrompt(self->player,MSG_DESTROY_OPPOSING_MONSTER);
  Ov002_StartSlotSelection(self->player,self->id,(int)Ov002_FitsSlotDestroyOpposingMonsters);
  return 0x7d;
 case 0x7d:
  if (!Ov002_IsTargetPicked()) return 0x7e;
  Ov002_DestroySlot(self,gOv002_Duel.selectedPlayer,gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex);
  return 0;
 default: return 0;
 }
}
