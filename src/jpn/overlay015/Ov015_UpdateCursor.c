#include "../game/ov015_core.h"

/* Moves the cursor on, or puts it on the row that is touched, and adds its sprite. */
int Ov015_UpdateCursor(Cursor *cursor, int time, SpriteManager *manager, Sprite **out) {
    int room = NNS_G2dGetOamManagerOamCapacity(&manager->oam);
    int offset;
    int oldRow = cursor->row;
    int position[2];
    int x, y;
    const void *cell;
    int count;
    Sprite *sprite;
    int remaining, elapsed;

    offset = 0;
    if (cursor->timer > 0) {
        cursor->timer -= time;
        if (cursor->timer < 0) {
            cursor->timer = 0;
        }
        remaining = cursor->timer;
        elapsed = FRAMES(CURSOR_FRAMES) - remaining;
        switch (cursor->state) {
        case CURSOR_GOES_UP:
            offset = -cursor->rowHeight * elapsed / CURSOR_FRAMES;
            if (remaining == 0) {
                cursor->row--;
                cursor->state = CURSOR_STILL;
                offset = 0;
            }
            break;
        case CURSOR_GOES_DOWN:
            offset = cursor->rowHeight * elapsed / CURSOR_FRAMES;
            if (remaining == 0) {
                cursor->row++;
                cursor->state = CURSOR_STILL;
                offset = 0;
            }
            break;
        }
    } else {
        if (!cursor->disabled) {
            if (Touch_IsHeld()) {
                Touch_GetPoint(&x, &y);
                if (x >= cursor->area.left && x <= cursor->area.right && y >= cursor->area.top
                    && y <= cursor->area.bottom) {
                    Ov015_SetCursorRow(cursor, (y - cursor->area.top) / cursor->rowHeight);
                }
                cursor->state = CURSOR_TOUCHED;
            } else {
                cursor->state = CURSOR_STILL;
            }
        } else {
            cursor->state = CURSOR_STILL;
        }
    }
    if (cursor->row < cursor->min) {
        cursor->row = cursor->min;
    } else if (cursor->row > cursor->max) {
        cursor->row = cursor->max;
    }
    if (oldRow != cursor->row) {
        PLAY_SOUND(SOUND_CURSOR);
    }
    NNS_G2dTickCellAnimation(&cursor->animation, time);
    cell = cursor->animation.cell;
    position[0] = FX(cursor->area.left);
    position[1] = FX(cursor->area.top + cursor->rowHeight * cursor->row) + offset;
    count = NNS_G2dMakeCellToOams(*out, (u16)room, cell, 0, position, 0, 0);
    sprite = *out;
    sprite += count;
    *out = sprite;
    return count;
}
