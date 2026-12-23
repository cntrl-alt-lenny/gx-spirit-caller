#include "../game/ov009_core.h"

/* Cells of pw_ue: each digit normal and dark, then these. */
enum { CELL_WRONG = 20, CELL_NO_DIGIT = 22, CELL_L, CELL_R = 25 };

typedef struct {
    u8 tiles[16];                   /* in steps of 8 */
} CursorTiles;
extern CursorTiles gOv009_CursorTiles;    /* the cursor glows: one of three pictures */

#define DRAW_CELL(n) func_0201e910(1, CELL(display, n), place, 0, 0, 0, 0, 3, 0xc00, 0, 0, 0)

/* Draws the eight digits with the cursor, and L and R; or the card. */
int Ov009_DrawDisplay(Display *display) {
    int isHeld = 0;
    int keys = data_02104acc.held;
    u32 digits = gOv009_Keypad.digits;
    int position = gOv009_Keypad.position;
    Sprite sprite;
    int place[2];
    CursorTiles cursor = gOv009_CursorTiles;
    int i, shift, x;

    switch (display->state) {
    case DISPLAY_IDLE:
        break;
    case DISPLAY_CHECKING:
        position = DIGITS - 1 - ((++display->timer >> 4) % DIGITS);
        break;
    case DISPLAY_RIGHT:
        if (display->cardShown == 0) {
            ++display->timer;
        }
        break;
    case DISPLAY_WRONG:
        if (display->timer <= 0x180) {
            ++display->timer;
        }
        break;
    }

    if (display->cardShown != 0) {
        func_0202d9a4();
    } else if (display->state < DISPLAY_RIGHT) {
        sprite.attr01 = (ATTR01_32X64 | ATTR01_Y(77)) | ATTR01_X(199 - position * 24);
        sprite.attr2 = ATTR2_PALETTE(4) | (cursor.tiles[(data_02103fcc.frame >> 2) & 15] << 3);
        MIi_CpuCopy16(&sprite, func_02005d90(1, 0), 6);
    }

    for (i = 0, shift = 0, x = 0; i < DIGITS; shift += 4, x += 24, ++i) {
        int digit = (digits >> shift) & 15;
        int isDark = 0;

        switch (display->state) {
        case DISPLAY_CHECKING:
            if (i == position) {
                if ((display->timer >> 2) & 1) {
                    isDark = 1;
                }
            }
            break;
        case DISPLAY_RIGHT:
        case DISPLAY_WRONG:
            if ((display->timer >> 2) & 1) {
                isDark = 1;
            }
            break;
        }
        place[1] = FX(81);
        place[0] = FX(201 - x);
        if (digit == NO_DIGIT) {
            DRAW_CELL(CELL_NO_DIGIT);
        } else if (display->state == DISPLAY_WRONG) {
            DRAW_CELL(CELL_WRONG + (isDark & 1));
        } else {
            DRAW_CELL((isDark & 1) + digit * 2);
        }
    }

    place[0] = FX(15);
    place[1] = FX(97);
    if (keys & KEY_L) {
        isHeld = 1;
    }
    DRAW_CELL((isHeld & 1) + CELL_L);
    place[0] = FX(227);
    place[1] = FX(97);
    isHeld = 0;
    if (keys & KEY_R) {
        isHeld = 1;
    }
    DRAW_CELL((isHeld & 1) + CELL_R);
    return 1;
}
