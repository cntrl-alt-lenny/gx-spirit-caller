#include "../game/ov008_core.h"

/* Draws the page. Two arrows at the sides blink as long as there are more packs there. */
void Ov008_DrawPackList(void) {
    int blink = (gSharedState.frame >> 4) & 1;

    Ov008_DrawPacks();
    if (gOv008_PackList.first) {
        DRAW_CELL(1 - blink, 62, CELL_MORE_LEFT);
    }
    if (gOv008_Shop.packCount > COLUMNS
            && gOv008_Shop.packCount - COLUMNS > gOv008_PackList.first) {
        DRAW_CELL(blink + 239, 62, CELL_MORE_RIGHT);
    }
    DRAW_CELL(46, 164, IS_BUTTON_DOWN(BUTTON_ALL) ? CELL_ALL + 1 : CELL_ALL);
    DRAW_CELL(74, 164, IS_BUTTON_DOWN(BUTTON_NONE) ? CELL_NONE + 1 : CELL_NONE);
    Ov008_DrawListScrollBar(gOv008_PackList.first, gOv008_Shop.packCount - COLUMNS);
    Ov008_DrawListCursor(gOv008_PackList.column);
    Ov008_DrawFrame();
}
