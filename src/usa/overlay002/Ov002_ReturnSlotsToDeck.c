#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests a move of the masked slots to the Deck. Returns the mask of changed slots. */
int Ov002_ReturnSlotsToDeck(Ov002Effect *effect, int mask) {
    return Ov002_MoveSlotsByEffect(effect, mask, DECK, 0);
}
