#include "../game/ov002_effect_steps.h"

extern void func_ov002_021dea38(unsigned int bit, unsigned int fld);

int Ov002_StartTributeSelf(Ov002Effect *effect, int unusedPrevious) {
    func_ov002_021dea38(effect->player, effect->slot);
    return 1;
}
