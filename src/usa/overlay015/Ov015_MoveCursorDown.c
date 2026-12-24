#include "../game/ov015_core.h"

int Ov015_MoveCursorDown(Cursor *cursor) {
    int rowHeight = cursor->rowHeight;
    int rows;

    if (rowHeight == 0) {
        rows = 0;
    } else {
        rows = (cursor->area.bottom - cursor->area.top) / rowHeight;
    }
    if (cursor->row == rows - 1) {
        return 0;
    }
    cursor->state = CURSOR_GOES_DOWN;
    cursor->timer = FRAMES(CURSOR_FRAMES);
    return 1;
}
