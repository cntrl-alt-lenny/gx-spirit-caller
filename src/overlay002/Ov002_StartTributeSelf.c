#include "game/ov002_effect_steps.h"

extern void func_ov002_021deb28(unsigned int bit, unsigned int fld);

int Ov002_StartTributeSelf(Ov002Effect *effect, int unusedPrevious) {
    func_ov002_021deb28(effect->player, effect->slot);
    return 1;
}
