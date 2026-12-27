#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Ov002Self;
struct Arg { unsigned short id; unsigned short side:1; unsigned short idx:5; unsigned short rest:10; };
struct State { char pad[0x5a8]; int mode; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player,int text);
extern int Ov002_DestroySlot(int a,int b,int c);
extern int Ov002_DrawCards(int player, int count);
extern int Ov002_FitsSlotDestroyOpposingMonsters(struct Ov002Self *effect,int player,
        int targetSlot);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern void Ov002_StartSlotSelection(int player,int selectionCard,int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestDiscard(int player,int count,int monstersOnly,int opposingEffect);
extern void Ov002_RequestDieRoll(int player, int slot);
int Ov002_ResolveDangerousMachineTYPE6(struct Arg *self) {
 switch(data_ov002_022ce1a8.mode) {
 case 0x80:
  Ov002_RequestDieRoll(self->side,self->idx);
  return 0x7f;
 case 0x7f:
  switch(data_ov002_022cf08c.replyValues[0]) {
  case 1: Ov002_RequestDiscard(self->side,1,0,0); return 0;
  case 2: Ov002_RequestDiscard(1-self->side,1,0,1); return 0;
  case 3: Ov002_DrawCards(self->side,1); return 0;
  case 4: Ov002_DrawCards(1-self->side,1); return 0;
  case 5: return Ov002_CountSlotsWhere(self,Ov002_FitsSlotDestroyOpposingMonsters) ? 0x7e : 0;
  case 6: Ov002_DestroySlot((int)self,self->side,self->idx); return 0;
  default: return 0;
  }
 case 0x7e:
  Ov002_ShowPrompt(self->side,MSG_DESTROY_OPPOSING_MONSTER);
  Ov002_StartSlotSelection(self->side,self->id,(int)Ov002_FitsSlotDestroyOpposingMonsters);
  return 0x7d;
 case 0x7d:
  if (!Ov002_IsTargetPicked()) return 0x7e;
  Ov002_DestroySlot((int)self,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea+data_ov002_022cf08c.selectedIndex);
  return 0;
 default: return 0;
 }
}
