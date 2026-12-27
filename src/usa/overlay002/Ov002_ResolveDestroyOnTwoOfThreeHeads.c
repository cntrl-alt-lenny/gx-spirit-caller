#include "../game/ov002_effect_steps.h"

extern char data_ov002_022d0d8c[];
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
extern int Ov002_TryDestroyFirstTarget(void *self);

int Ov002_ResolveDestroyOnTwoOfThreeHeads(Ov002Effect *effect) {
    int f5a8;

    if (effect->effectNegated != 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto retzero;
    }
    f5a8 = EFFECTS.resolveResult;
    if (f5a8 == 0x7f) {
        goto case7f;
    }
    if (f5a8 != 0x80) {
        goto retzero;
    }
    Ov002_RequestCoinToss(effect->player, effect->slot, 3, 1);
    return 0x7f;
case7f:
    if (*(u16 *)(data_ov002_022d0d8c + 0xb2) >= 2) {
        Ov002_TryDestroyFirstTarget(effect);
    }
    return 0;
retzero:
    return 0;
}
