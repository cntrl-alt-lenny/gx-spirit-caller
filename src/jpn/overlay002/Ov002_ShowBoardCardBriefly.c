#include "../game/ov002_markers.h"

enum { PREVIEW_TICKS = 96 };

extern void Ov002_SetCardTextView(int showText);

void Ov002_ShowBoardCardBriefly(Ov002BoardMarkers *board, int player, int area, int index) {
    Ov002Cursor location;

    location.player = player;
    location.area = area;
    location.index = index;
    location.visible = 1;
    location.unk15 = 0;
    board->cursor = location;
    board->previewTicks = PREVIEW_TICKS;
    Ov002_SetCardTextView(1);
}
