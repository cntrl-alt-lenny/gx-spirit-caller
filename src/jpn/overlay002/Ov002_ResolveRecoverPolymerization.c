#include "game/card_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveRecoverPolymerization(Ov002Effect *effect) {
    int index = Ov002_FindLastInGraveByName(effect->player, POLYMERIZATION);

    if (index >= 0) {
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &DUEL.players[effect->player & 1].grave[index]);
    }
    return 0;
}
