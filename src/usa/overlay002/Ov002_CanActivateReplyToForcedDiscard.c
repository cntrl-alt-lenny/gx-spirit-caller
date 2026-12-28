#include "../game/ov002_chain.h"

/* Bits of Ov002_GetDiscardSides, seen from the player of that effect. */
enum { DISCARDS_OWN_HAND = 1, DISCARDS_OTHER_HAND = 2 };

extern int Ov002_GoesToGrave(int arg0);
extern int Card_IsMonster(int id);
extern int Ov002_GetDiscardSides(Ov002Effect *arg0);

/* Answers an opposing effect that makes this side discard. This card must be able to go to the
 * Graveyard. A Spell or Trap can only be answered when it is played (category 0). */
int Ov002_CanActivateReplyToForcedDiscard(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_GoesToGrave(effect->copy) == 0) {
        return 0;
    }
    if (previous == 0) {
        return 0;
    }
    if (previous->player == effect->player) {
        return 0;
    }
    if (Card_IsMonster(previous->id) == 0) {
        if (previous->category != 0) {
            return 0;
        }
    }
    return (Ov002_GetDiscardSides(previous) & DISCARDS_OTHER_HAND) > 0;
}
