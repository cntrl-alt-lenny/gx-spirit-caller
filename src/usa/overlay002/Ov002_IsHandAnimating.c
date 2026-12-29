#include "../game/ov002_board.h"

int Ov002_IsHandAnimating(Ov002HandView *hand) {
    int i;
    Ov002BoardCard *card = hand->cards;

    for (i = 0; i < HAND_WINDOW; i++, card++) {
        if (Ov002_GetCardAnimationBusyValue(card)) {
            return 1;
        }
    }
    return hand->shuffleTicks != 0;
}
