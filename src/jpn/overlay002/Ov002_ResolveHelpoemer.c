#include "../game/ov002_chain.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_resolve_moves.h"

/* Discards only while this card is still in the grave. */
int Ov002_ResolveHelpoemer(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    return Ov002_ResolveRandomOpponentDiscard(effect, previous);
}
