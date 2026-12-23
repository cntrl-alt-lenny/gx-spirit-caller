#include "../game/ov019_core.h"

/* The row under the stylus, or -1. */
int Ov019_GetTouchedRow(DuelistList *list) {
    Button row;
    u32 i;

    row.x = 6;
    row.width = 218;
    row.height = 16;
    row.priority = 0;
    row.order = 0;
    for (i = 0; (int)i < SHOWN_ROWS(list); i++) {
        row.y = 12 + i * ROW_HEIGHT;
        if (Ov019_IsTouchInRect(&row) != 0) {
            return i;
        }
    }
    return -1;
}
