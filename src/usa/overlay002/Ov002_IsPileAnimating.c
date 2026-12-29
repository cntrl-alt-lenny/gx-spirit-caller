#include "../game/ov002_board.h"

int Ov002_IsPileAnimating(Ov002PileView *pile) {
    if (Ov002_GetCardAnimationDelay(&pile->top) != 0) {
        return 1;
    }
    return Ov002_GetCardAnimationDelay(&pile->second) != 0;
}
