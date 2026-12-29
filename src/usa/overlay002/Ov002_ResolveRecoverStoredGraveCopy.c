#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveRecoverStoredGraveCopy(Ov002Effect *effect) {
    int idx = Ov002_FindInGrave(effect->player, effect->copy);

    if (idx >= 0) {
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player, &DUEL.players[effect->player & 1].grave[idx]);
    }
    return 0;
}
