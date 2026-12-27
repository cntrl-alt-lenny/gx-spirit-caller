#include "../game/ov002_board.h"

extern int Ov002_GetCardAnimationDelay(Ov002BoardCard *card);

int Ov002_IsPileAnimating(Ov002PileView *pile) {
    if (Ov002_GetCardAnimationDelay(&pile->top) != 0) {
        return 1;
    }
    return Ov002_GetCardAnimationDelay(&pile->second) != 0;
}
