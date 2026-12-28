#include "../game/ov002_board.h"

void Ov002_InitHandView(Ov002HandView *hand, int player) {
    hand->player = player;
    hand->count = 0;
    hand->first = 0;
    hand->arrowHold = 0;
    hand->previousHold = 0;
    hand->shuffleTicks = 0;
    hand->highlightedArrow = 0;
}
