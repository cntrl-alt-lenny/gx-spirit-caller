#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon_rules.h"

/* The card's own slot must lack the Special Summon mark. */
int Ov002_CanListSummonIfNoSpecialSummonMark(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if ((SLOT(effect->player, effect->slot).flags >> 18) & 1) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) > 0;
}
