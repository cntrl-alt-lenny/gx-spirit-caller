#include "game/ov002_effect.h"
#include "game/ov002_card_search.h"

/* True only if the other player has a Spell in the hand. */
int Ov002_CanActivateTheEyeOfTruth(Ov002Effect *effect) {
    return Ov002_FindSpellInHand(1 - effect->player) >= 0;
}
