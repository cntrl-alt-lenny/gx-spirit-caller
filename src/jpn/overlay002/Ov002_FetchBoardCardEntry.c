#include "../game/ov002_board.h"
#include "../game/ov002_field.h"

extern Ov002BoardCard *Ov002_ScrollToHandCardEntry(Ov002HandView *hand, int index);

/* Field lookups add the index to the area. An index of 256 selects the extra monster row. */
Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player, int area,
        int index) {
    unsigned slot;

    switch (area) {
    case EXTRA_DECK:
    case DECK:
    case GRAVE:
    case REMOVED:
        if (area < EXTRA_DECK) {
            return 0;
        }
        return &board->piles[player][area - EXTRA_DECK].top;
    case HAND:
        return Ov002_ScrollToHandCardEntry(&board->hands[player], index);
    }
    slot = area + index;
    if (slot <= FIELD_SLOT) {
        return &board->field[player][slot];
    }
    if ((unsigned)area > LAST_MONSTER_SLOT) {
        return 0;
    }
    return &board->extra[player][area];
}
