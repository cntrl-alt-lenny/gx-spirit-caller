#include "../game/ov002_board.h"

extern void Ov002_UpdateBoardCard(Ov002BoardCard *card);

void Ov002_UpdatePileView(Ov002PileView *pile) {
    Ov002_UpdateBoardCard(&pile->top);
    Ov002_UpdateBoardCard(&pile->second);
}
