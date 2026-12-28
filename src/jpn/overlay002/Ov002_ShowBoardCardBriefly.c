#include "../game/ov002_board.h"

#include "../game/ov002_markers.h"

extern void Ov002_SetCardTextView(int showText);

void Ov002_ShowBoardCardBriefly(Ov002BoardMarkers *board, int player, int area, int index) {
    Ov002Cursor location;

    location.player = player;
    location.area = area;
    location.index = index;
    location.visible = 1;
    location.unk15 = 0;
    board->cursor = location;
    board->previewTicks = 0x60;
    Ov002_SetCardTextView(1);
}
