#include "game/ov002_effect.h"
#include "game/ov002_choose_targets.h"

struct Ov002Effect;

/* Another monster than the first target, on the same side. Immunity to the effect does not count. */
int Ov002_FitsSameSideAlternateMonster(Ov002Effect *effect, int player, int slot) {
    if (slot >= 5) {
        return 0;
    }
    if (player != (Ov002_GetTargetSlot(effect, 0) & 0xff)) {
        return 0;
    }
    return Ov002_IsAlternateEffectTarget(effect, player, slot);
}
