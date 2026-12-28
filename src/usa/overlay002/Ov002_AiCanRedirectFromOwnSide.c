#include "../game/ov002_ai.h"

extern int Ov002_IsAlternateEffectTarget(Ov002Effect *, int player, int idx);
extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);

int Ov002_AiCanRedirectFromOwnSide(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (effect->player != (Ov002_GetTargetSlot((void *)previous, 0) & 0xff)) {
        return 0;
    }
    int i;

    for (i = 0; i <= FIELD_SLOT; i++) {
        if (Ov002_IsAlternateEffectTarget(previous, 1 - effect->player, i) != 0) {
            return 1;
        }
    }
    return 0;
}
