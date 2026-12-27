#include "../game/ov002_effect_steps.h"

extern void func_ov002_021d6ba8(Ov002Effect *self, unsigned int player, unsigned int idx);

int Ov002_ResolveSetSelfFaceDownDefence(Ov002Effect *effect) {
    func_ov002_021d6ba8(effect, effect->player, effect->slot);
    return 0;
}
