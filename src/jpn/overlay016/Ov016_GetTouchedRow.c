#include "../game/ov016_core.h"

/* The row under the stylus, or -1. */
int Ov016_GetTouchedRow(Roster *roster) {
    Button row;
    u32 i;

    row.x = 6;
    row.width = 218;
    row.height = 16;
    row.priority = 0;
    row.order = 0;
    for (i = 0; (int)i < SHOWN_ROWS(roster); i++) {
        row.y = 12 + i * ROW_HEIGHT;
        if (Ov016_IsTouchInRect(&row) != 0) {
            return i;
        }
    }
    return -1;
}
