#include "../game/ov002_turn.h"
#include "game/card_ids.h"

extern int Ov002_CountInHand(int player, int cardId);

int Ov002_HasExodiaInHand(int player) {
    if (Ov002_CountInHand(player, RIGHT_LEG_OF_THE_FORBIDDEN_ONE) == 0) {
        return 0;
    }
    if (Ov002_CountInHand(player, LEFT_LEG_OF_THE_FORBIDDEN_ONE) == 0) {
        return 0;
    }
    if (Ov002_CountInHand(player, RIGHT_ARM_OF_THE_FORBIDDEN_ONE) == 0) {
        return 0;
    }
    if (Ov002_CountInHand(player, LEFT_ARM_OF_THE_FORBIDDEN_ONE) == 0) {
        return 0;
    }
    return Ov002_CountInHand(player, EXODIA_THE_FORBIDDEN_ONE) != 0;
}
