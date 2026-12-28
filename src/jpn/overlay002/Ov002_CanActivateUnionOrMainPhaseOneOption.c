#include "../game/ov002_effect.h"
#include "ov002_core.h"

typedef unsigned short u16;

extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanActivateUnionEquipOrSummon(Ov002Effect *effect, Ov002Effect *context);

int Ov002_CanActivateUnionOrMainPhaseOneOption(Ov002Effect *self, Ov002Effect *arg1) {
    if (self->slot >= 5 && D016C->f_cf8 == 2) {
        if (Ov002_CountActiveCards(0x13f2) == 0)
            return 2;
    }
    return Ov002_CanActivateUnionEquipOrSummon(self, arg1);
}
