#include "../game/ov002_effect.h"

struct G { char pad[0x5b8]; int state; };
extern struct G gOv002_Chain;
struct Battle { int player; int other; };
extern struct Battle gOv002_Battle;
extern int gOv002_PlayerTypes[];
extern struct { char pad[0xd44]; int v; } data_ov002_022d008c;
extern int Ov002_AskYesNo(int text);
extern int Ov002_CanActivateRedirectAttackOrEffect(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern int Ov002_ChooseReplacementEffectTarget(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous);
/* targets[1] of the effect keeps which of the two choices was made. */
int Ov002_ChooseShift(Ov002Effect *self, Ov002Effect *other) {
 int a, b;
 switch (gOv002_Chain.state) {
 case 0:
  a = Ov002_CanActivateRedirectAttackOrEffect(self, other) == 2;
  b = self->event == 0x12 && gOv002_Battle.player != self->player && gOv002_Battle.other == self->player && Ov002_CountFittingSlots(self) != 0;
  if (a && b) {
   gOv002_Chain.state = 10;
   return 0;
  }
  if (a) self->targets[1] = 1; else self->targets[1] = 2;
  break;
 case 10:
  if (gOv002_PlayerTypes[self->player] == 1) data_ov002_022d008c.v = 2;
  else Ov002_AskYesNo(0x109);
  gOv002_Chain.state++;
  return 0;
 case 11:
  self->targets[1] = data_ov002_022d008c.v + 1;
  gOv002_Chain.state = 0;
  break;
 }
 switch (self->targets[1]) {
 case 1: return Ov002_ChooseReplacementEffectTarget(self, other);
 case 2: return Ov002_ChooseFieldTarget(self, other);
 }
 return 1;
}
