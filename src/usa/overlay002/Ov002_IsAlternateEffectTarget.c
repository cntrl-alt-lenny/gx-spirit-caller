#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

/* Test an occupied slot other than the first target, ignoring immunity. */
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
    EFFECTS.ignoreSpellTrapImmunity = 1;
    result = Ov002_EffectFitsSlot(effect, player, slot);
    EFFECTS.ignoreSpellTrapImmunity = 0;
    return result;
}
