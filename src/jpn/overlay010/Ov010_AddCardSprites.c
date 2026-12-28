#include "../game/ov010_core.h"

#define ATTR01_BITMAP 0xc00
#define ATTR01_MOSAIC 0x1000

/* Adds the picture of the card, four bitmap sprites of 64 by 64 pixels, at the left of the upper
 * screen. The weight goes to the four bits where other sprites have their palette: 0 hides the
 * picture, 15 is all of it. Then BG3 also gets darker beside it, behind the text. */
int Ov010_AddCardSprites(Sprite **out, int tile, int weight) {
    int column, row;

    if (weight > 15) {
        weight = 15;
    }
    for (row = 0; row < 2; row++) {
        for (column = 0; column < 2; column++) {
            Sprite *sprite = *out;
            int x = column * 64 - 16;
            int y = row * 64 + 28;

            sprite->attr01 = ATTR01_Y(y) | (ATTR01_64X64 | ATTR01_MOSAIC | ATTR01_BITMAP)
                | ATTR01_X(x);
            sprite->attr2 = (tile + column * 8 + row * 128) | ATTR2_PRIORITY(3)
                | ATTR2_PALETTE(weight);
            (*out)++;
        }
    }
    if (weight == 15) {
        REG_WININ = (REG_WININ & ~WINDOW_0_MASK) | (ALL_PLANES | WINDOW_EFFECTS);
        REG_WINOUT = (REG_WINOUT & ~WINDOW_0_MASK) | ALL_PLANES;
        REG_WIN0H = WINDOW_LIMITS(96, 251);
        REG_WIN0V = WINDOW_LIMITS(24, 174);
        REG_DISPCNT = (REG_DISPCNT & ~WINDOWS_MASK) | WINDOW_0_ON;
        G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG3, -8);
    } else {
        REG_WININ = (REG_WININ & ~WINDOW_0_MASK) | (ALL_PLANES | WINDOW_EFFECTS);
        REG_WINOUT = (REG_WINOUT & ~WINDOW_0_MASK) | (ALL_PLANES | WINDOW_EFFECTS);
        REG_WIN0H = 0;
        REG_WIN0V = WINDOW_LIMITS(0, 192);
        REG_DISPCNT &= ~WINDOWS_MASK;
    }
    return 4;
}
