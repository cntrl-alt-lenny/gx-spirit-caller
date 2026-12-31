#include "../game/ov002_effect.h"
#include "../game/ov002_prompt.h"

int Ov002_ChooseMonsterTypeOutsideDamageCalc(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event == 0xd) {
        return 1;
    }
    return Ov002_ChooseMonsterType(self, arg);
}
