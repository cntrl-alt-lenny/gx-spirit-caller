#include "../game/ov002_effect.h"

/* Ov002_CanActivateDiscardSpellWithFreeZone: E5 chain helper1(bit0) eq early + tail. */

extern int Ov002_CountFreeMonsterZones(int bit);
extern int Ov002_CanActivateDiscardSpellOnce(Ov002Effect *self, Ov002Effect *arg);

int Ov002_CanActivateDiscardSpellWithFreeZone(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CountFreeMonsterZones(self->player) == 0) return 0;
    return Ov002_CanActivateDiscardSpellOnce(self, arg1);
}
