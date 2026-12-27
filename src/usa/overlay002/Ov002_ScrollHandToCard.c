#include "../game/ov002_board.h"

/* Only refresh if the card falls outside the eight visible positions. */
extern void Ov002_RefreshHandView(Ov002HandView *hand, int index, int clearRevealed);

int Ov002_ScrollHandToCard(Ov002HandView *hand, int index) {
    int first = hand->first;

    if (index < first) {
        Ov002_RefreshHandView(hand, index, 0);
        return 1;
    }
    if (index < first + HAND_WINDOW) {
        return 0;
    }
    Ov002_RefreshHandView(hand, index - (HAND_WINDOW - 1), 0);
    return 1;
}
