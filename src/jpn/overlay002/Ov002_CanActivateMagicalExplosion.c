#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"

/* Needs a Spell Card in the Graveyard and an empty hand. */
int Ov002_CanActivateMagicalExplosion(Ov002Effect *effect) {
    if (Ov002_CountInGraveByType(effect->player, CARD_TYPE_SPELL) != 0) {
        return DUEL.players[effect->player & 1].handCount == 0;
    }
    return 0;
}
