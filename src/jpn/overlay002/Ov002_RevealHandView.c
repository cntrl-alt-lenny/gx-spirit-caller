#include "../game/ov002_board.h"

void Ov002_RevealHandView(Ov002HandView *hand, int reveal) {
    int i;
    Ov002BoardCard *entry;

    if (reveal == 0) {
        return;
    }
    entry = hand->cards;
    for (i = 0; i < HAND_WINDOW; i++, entry++) {
        if (i < hand->count) {
            Ov002BoardLocation location = entry->location;
            location.faceUp = (unsigned short)reveal;
            location.battlePosition = 0;
            entry->location = location;
            entry->moveTicks = CARD_MOVE_TICKS;
        }
    }
}
