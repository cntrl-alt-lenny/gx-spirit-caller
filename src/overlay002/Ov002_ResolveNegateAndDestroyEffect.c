#include "game/ov002_effect_steps.h"

extern void func_ov002_021d8904(int player, int area, int copy);
extern int func_ov002_021de598(int, int, int);

int Ov002_ResolveNegateAndDestroyEffect(int effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    previous->activationNegated = 1;
    previous->effectNegated = previous->activationNegated;
    previous->sendToGrave = previous->effectNegated;
    func_ov002_021d8904(previous->player, previous->slot, previous->copy);
    if (previous->slot <= FIELD_SLOT) {
        func_ov002_021de598(effect, previous->player, previous->slot);
    }
    return 0;
}
