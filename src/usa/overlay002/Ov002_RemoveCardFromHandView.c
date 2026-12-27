#include "../game/ov002_board.h"

extern void Ov002_RefreshHandView(Ov002HandView *hand, int index, int clearRevealed);

void Ov002_RemoveCardFromHandView(Ov002HandView *hand, int index) {
    int i;

    for (i = 0; i < 4; i++) {
        if (i == index / 32) {
            unsigned int mask = (1 << (index & 0x1f)) - 1;
            unsigned int word = hand->revealed[i];
            hand->revealed[i] = (word & mask) | (~mask & (word >> 1));
        } else if (i > index / 32) {
            hand->revealed[i] >>= 1;
        }
    }
    hand->count -= 1;
    Ov002_RefreshHandView(hand, hand->first, 0);
}
