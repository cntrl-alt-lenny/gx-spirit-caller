#include "game/ov002_effect_steps.h"
#include "game/ov002_card_search.h"
#include "game/ov002_field_counts.h"
#include "game/ov002_summon_rules.h"

/* Off the field: the card is in the hand, and every monster of the player can be tributed (at least
 * one). On the field: the value stored for this copy must be above 0. */
int Ov002_CanTributeAllOrUseCopyEffect(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int tributable;

    if (effect->category == OFF_FIELD_TRIGGER) {
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CountInHand(effect->player, effect->id) == 0) {
            return 0;
        }

        tributable = Ov002_CountTributableMonstersExcept(effect->player, -1);
        if (tributable != 0) {
            return tributable == Ov002_CountMonsters(effect->player);
        }
        return 0;
    }

    return Ov002_GetCopyEffectValue(effect->copy, effect->id) > 0;
}
