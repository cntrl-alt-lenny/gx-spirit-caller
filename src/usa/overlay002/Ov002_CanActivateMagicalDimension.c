#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

enum { TYPE_SPELLCASTER = 18 };

/* Needs a face-up Spellcaster and a hand card that can be listed. The list filter is the index of the
 * hand card to test. */
int Ov002_CanActivateMagicalDimension(Ov002Effect *effect) {
    u32 handIndex;

    if (!Ov002_CountFaceUpMonstersOfType(effect->player, TYPE_SPELLCASTER)) {
        return 0;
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
