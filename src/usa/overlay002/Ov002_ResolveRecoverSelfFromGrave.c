#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveRecoverSelfFromGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int index = Ov002_FindInGrave(effect->player, effect->copy);

    if (index >= 0) {
        Ov002_ReturnGraveCardToHandOrExtra(effect, effect->player,
                &DUEL.players[effect->player & 1].grave[index]);
    }
    return 0;
}
