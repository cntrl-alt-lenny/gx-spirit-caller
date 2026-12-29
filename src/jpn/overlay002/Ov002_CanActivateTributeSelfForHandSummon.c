#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

/* The tribute frees its own zone, so a full field is allowed if that zone stays usable.
 * The list handler of this card tests one hand card at a time. */
int Ov002_CanActivateTributeSelfForHandSummon(Ov002Effect *effect) {
    u32 handIndex;

    if (!Ov002_CanTribute(effect->player, effect->player, effect->slot)) {
        return 0;
    }
    if (!Ov002_CountFreeMonsterZonesFor(effect,effect->player)) {
        if (!Ov002_IsZoneUsable(effect->player, effect->slot)) {
            return 0;
        }
    }
    if (!Ov002_CanSpecialSummon(effect->player)) {
        return 0;
    }
    for (handIndex = 0; handIndex < DUEL.players[effect->player & 1].handCount; handIndex++) {
        if (Ov002_CountListableCards(effect->player, effect->id, handIndex)) {
            return 1;
        }
    }
    return 0;
}
