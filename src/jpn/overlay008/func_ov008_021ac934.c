#include "../game/ov008_core.h"

/* The scroll bar under the packs with its two arrows. The knob is missing when all packs fit on the
 * screen. */
void Ov008_DrawListScrollBar(int position, int max) {
    int x = 40;

    DRAW_CELL(27, 126, CELL_BAR);
    DRAW_CELL(19, 126, IS_BUTTON_DOWN(BUTTON_LEFT) ? CELL_LEFT + 1 : CELL_LEFT);
    DRAW_CELL(211, 126, IS_BUTTON_DOWN(BUTTON_RIGHT) ? CELL_RIGHT + 1 : CELL_RIGHT);
    if (gOv008_Shop.packCount <= COLUMNS) {
        return;
    }
    if (position == 0) {
        x = 40;
    } else if (position == max) {
        x = 190;
    } else {
        x += 150 * position / max;
        if (x < 40) {
            x = 40;
        } else if (x > 190) {
            x = 190;
        }
    }
    DRAW_CELL(x, 126, IS_BUTTON_DOWN(BUTTON_SCROLL_BAR) ? CELL_KNOB + 1 : CELL_KNOB);
}
