#include "../game/ov002_chain.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ResolveRandomOpponentDiscard(Ov002Effect *effect, Ov002Effect *unusedPrevious);

/* Discards only while this card is still in the grave. */
int Ov002_ResolveHelpoemer(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    return Ov002_ResolveRandomOpponentDiscard(effect, previous);
}
