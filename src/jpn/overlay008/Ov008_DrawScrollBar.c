#include "../game/ov008_core.h"

/* The vertical scroll bar with its two arrows; without `enabled` the knob is missing. */
void Ov008_DrawScrollBar(int position, int max, int enabled) {
    int y = 46;

    if (enabled != 0) {
        if (position != 0) {
            if (position == max) {
                y = 109;
            } else {
                int distance = (position << 6) - position;

                y = y + distance / max;
                if (y < 46) {
                    y = 46;
                } else if (y > 109) {
                    y = 109;
                }
            }
        }
        DRAW_CELL(220, y,
            IS_BUTTON_DOWN(BUTTON_SCROLL_BAR) ? CELL_KNOB_VERTICAL + 1 : CELL_KNOB_VERTICAL);
    }
    DRAW_CELL_BEHIND(220, 41, CELL_BAR_VERTICAL);
    DRAW_CELL_BEHIND(220, 25, IS_BUTTON_DOWN(BUTTON_UP) ? CELL_UP + 1 : CELL_UP);
    DRAW_CELL_BEHIND(220, 130, IS_BUTTON_DOWN(BUTTON_DOWN) ? CELL_DOWN + 1 : CELL_DOWN);
}
