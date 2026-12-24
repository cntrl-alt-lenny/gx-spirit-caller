#include "../game/ov015_core.h"

int Ov015_MoveCursorUp(Cursor *cursor) {
    if (cursor->row == 0) {
        return 0;
    }
    cursor->state = CURSOR_GOES_UP;
    cursor->timer = FRAMES(CURSOR_FRAMES);
    return 1;
}
