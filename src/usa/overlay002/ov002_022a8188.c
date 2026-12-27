#include "../game/ov002_markers.h"

void Ov002_ClearSelectableMasks(Ov002BoardMarkers *board) {
    board->selectable[1] = 0;
    board->selectable[0] = 0;
}
