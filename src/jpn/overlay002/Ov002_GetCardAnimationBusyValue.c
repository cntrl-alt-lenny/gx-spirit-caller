#include "../game/ov002_board.h"

int Ov002_GetCardAnimationBusyValue(Ov002BoardCard *card) {
    if (!card->active) {
        return 0;
    }
    return card->flashTicks ? 1 : card->moveTicks;
}
