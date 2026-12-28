#include "../game/ov002_markers.h"

extern void Ov002_DrawOpponentWaitIcon(Ov002BoardMarkers *self);
extern void Ov002_DrawDuelTimers(void *board);

void Ov002_DrawBoardTimersAndWaitIcon(Ov002BoardMarkers *board) {
    Ov002_DrawOpponentWaitIcon(board);
    Ov002_DrawDuelTimers(board);
}
