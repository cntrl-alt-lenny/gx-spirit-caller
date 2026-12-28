#include "../game/ov002_view.h"

extern int Ov002_AreBoardCardsMoving(Ov002BoardEntries *board);

int Ov002_IsBoardBusy(Ov002BoardView *board) {
    if (board->previewTicks != 0) {
        return 1;
    }
    if (board->timer5C0 != 0) {
        return 1;
    }
    if (board->timer5E8 != 0) {
        return 1;
    }
    if (board->arrowState == ARROW_LAUNCH && board->arrowProgress < ARROW_MOVE_END) {
        return 1;
    }
    return Ov002_AreBoardCardsMoving(&board->entries);
}
