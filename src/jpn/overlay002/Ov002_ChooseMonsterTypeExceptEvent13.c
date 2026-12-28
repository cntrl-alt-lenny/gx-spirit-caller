#include "../game/ov002_effect.h"
extern int Ov002_ChooseMonsterType(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ChooseMonsterTypeExceptEvent13(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 0xd) return 1;
    return Ov002_ChooseMonsterType(self, arg);
}
