#include "../game/ov002_effect_steps.h"

extern int Ov002_GoesToGrave(int copy);
extern int Card_IsMonster(int id);
extern int Ov002_GetDiscardSides(Ov002Effect *effect);

/* A bit of Ov002_GetDiscardSides, seen from the player of that effect. */
enum { DISCARDS_OWN_HAND = 1 };

/* Replies to an opposing link that makes its own player discard, while this card would go to
 * the Graveyard. A link that is not a monster's must be of category 0. */
int Ov002_CanActivateReplyToUserDiscard(Ov002Effect *effect, Ov002Effect *previous) {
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
    return (Ov002_GetDiscardSides(previous) & DISCARDS_OWN_HAND) > 0;
}
