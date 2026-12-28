#include "../game/ov002_board.h"

extern void Ov002_UpdateBoardCard(Ov002BoardCard *card);
extern void Ov002_RefreshHandView(Ov002HandView *hand, int index, int clearRevealed);

void Ov002_UpdateHandView(Ov002HandView *hand) {
    int i;
    Ov002BoardCard *entry;

    entry = hand->cards;
    for (i = 0; i < HAND_WINDOW; i++) {
        Ov002_UpdateBoardCard(entry);
        entry++;
    }
    entry = hand->cards;
    for (i = 0; i < HAND_WINDOW; i++) {
        int index = hand->first + i;
        if (index < hand->count) {
            Ov002BoardLocation location = entry->location;
            if (location.faceUp) {
                hand->revealed[index / 32] |= 1 << (index & 0x1f);
            }
        }
        entry++;
    }
    if (hand->previousHold == hand->arrowHold) {
        hand->arrowHold = 0;
    }
    hand->previousHold = hand->arrowHold;
    if (hand->shuffleTicks != 0) {
        hand->shuffleTicks = hand->shuffleTicks - 1;
        if (hand->shuffleTicks == HAND_SHUFFLE_TICKS / 2) {
            Ov002_RefreshHandView(hand, hand->first, 1);
        }
    }
}
