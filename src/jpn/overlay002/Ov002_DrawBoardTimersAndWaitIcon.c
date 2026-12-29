#include "../game/ov002_markers.h"
#include "../game/ov002_view.h"

void Ov002_DrawBoardTimersAndWaitIcon(Ov002BoardMarkers *board) {
    Ov002_DrawOpponentWaitIcon(board);
    Ov002_DrawDuelTimers(board);
}
