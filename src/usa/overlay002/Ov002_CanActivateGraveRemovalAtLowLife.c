#include "../game/ov002_chain.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_card_search.h"

/* Needs 3000 life points or fewer, and a listable card in a graveyard that may lose cards. */
int Ov002_CanActivateGraveRemovalAtLowLife(Ov002Effect *effect, Ov002Effect *context) {
    int lifePoints = DUEL.players[effect->player & 1].lifePoints;

    if (lifePoints > 3000) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, context);
}
