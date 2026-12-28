#include "../game/ov002_effect.h"

enum { DISCARDS_OTHER_HAND = 2 };

extern int Ov002_GoesToGrave(int copy);
extern int Card_IsMonster(int id);
extern int Ov002_GetDiscardSides(Ov002Effect *effect);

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
