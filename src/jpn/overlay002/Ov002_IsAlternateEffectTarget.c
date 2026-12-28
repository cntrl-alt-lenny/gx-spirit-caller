#include "../game/ov002_effect_steps.h"

/* Would the effect fit this slot instead of its first target? Immunity is ignored: the immunity
 * masks read 0 while EFFECTS.pad5c4 is set. */
int Ov002_IsAlternateEffectTarget(Ov002Effect *effect, int player, int slot) {
    int result;

    if (!effect) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_GetTargetSlot(effect, 0) == (u16)((u8)player | ((u8)slot << 8))) {
        return 0;
    }
    *(int *)EFFECTS.pad5c4 = 1;
    result = Ov002_EffectFitsSlot(effect, player, slot);
    *(int *)EFFECTS.pad5c4 = 0;
    return result;
}
