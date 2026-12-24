#include "../game/ov015_core.h"

/* Sets the first and the last row that the cursor can reach, within its area. */
void Ov015_SetCursorRange(Cursor *cursor, int min, int max) {
    int last;

    if (min < 0) {
        min = 0;
    }
    last = (cursor->area.bottom - cursor->area.top) / cursor->rowHeight - 1;
    if (max > last) {
        max = last;
    }
    cursor->min = min;
    cursor->max = max;
}
