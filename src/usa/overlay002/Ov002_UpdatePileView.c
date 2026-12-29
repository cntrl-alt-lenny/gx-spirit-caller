#include "../game/ov002_board.h"

void Ov002_UpdatePileView(Ov002PileView *pile) {
    Ov002_UpdateBoardCard(&pile->top);
    Ov002_UpdateBoardCard(&pile->second);
}
