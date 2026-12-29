#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests a move of the masked slots to the Deck. Returns the mask of changed slots. */
int Ov002_ReturnSlotsToDeck(Ov002Effect *effect, int mask) {
    return Ov002_MoveSlotsByEffect(effect, mask, DECK, 0);
}
