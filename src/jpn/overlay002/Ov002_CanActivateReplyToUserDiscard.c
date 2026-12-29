#include "../game/ov002_effect.h"
#include "../game/card_text.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_leave_field.h"

enum { DISCARDS_OWN_HAND = 1 };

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
