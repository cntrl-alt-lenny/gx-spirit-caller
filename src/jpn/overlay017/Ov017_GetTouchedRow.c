#include "../game/ov017_core.h"

/* The row under the stylus, or -1. */
int Ov017_GetTouchedRow(ChoiceList *list) {
    Button row;
    int i, y;

    row.x = 8;
    row.width = 216;
    row.height = 16;
    row.priority = 0;
    row.order = 0;
    y = 16;
    for (i = 0; i < SHOWN_ROWS(list); i++) {
        row.y = y;
        if (Ov017_IsTouchInRect(&row)) {
            return i;
        }
        y += ROW_HEIGHT;
    }
    return -1;
}
