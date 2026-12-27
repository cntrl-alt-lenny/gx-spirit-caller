#include "../game/ov002_board.h"

extern int Ov002_GetCardAnimationDelay(Ov002BoardCard *card);

int Ov002_IsHandAnimating(Ov002HandView *hand) {
    int i;
    Ov002BoardCard *card = hand->cards;

    for (i = 0; i < HAND_WINDOW; i++, card++) {
        if (Ov002_GetCardAnimationDelay(card)) {
            return 1;
        }
    }
    return hand->shuffleTicks != 0;
}
