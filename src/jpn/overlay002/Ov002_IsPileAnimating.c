#include "../game/ov002_board.h"

int Ov002_IsPileAnimating(Ov002PileView *pile) {
    if (Ov002_GetCardAnimationBusyValue(&pile->top) != 0) {
        return 1;
    }
    return Ov002_GetCardAnimationBusyValue(&pile->second) != 0;
}
