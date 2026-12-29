#include "../game/ov002_view.h"

int Ov002_IsBoardBusy(Ov002BoardView *board) {
    if (board->previewTicks != 0) {
        return 1;
    }
    if (board->markFade != 0) {
        return 1;
    }
    if (board->linkTimer != 0) {
        return 1;
    }
    if (board->arrowState == ARROW_LAUNCH && board->arrowProgress < ARROW_MOVE_END) {
        return 1;
    }
    return Ov002_AreBoardCardsAnimating(&board->entries);
}
