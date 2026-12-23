/* func_ov004_021f0e64: move the sprites of the manual connection settings
 * screen to match the scroll position. The five row sprites follow the list,
 * the logo shows only while the first line is visible, and the two sprites
 * for lines 2 and 6 are moved off screen when their line is scrolled away. */

#include "ov004_wifi.h"

typedef struct BgText BgText;

extern u16 data_ov004_02293bd0;

static inline void SetSpritePosition(Sprite *sprite, int x, int y) {
    sprite->attr01 = (sprite->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

/* The callers read into signed variables, hence the casts there; without them the
 * compiled code comes out shorter than the original. */
static inline void GetSpritePosition(const Sprite *sprite, u32 *x, u32 *y) {
    *x = (sprite->attr01 & 0x01ff0000) >> 16;
    *y = sprite->attr01 & 0xff;
}

void func_ov004_021f0e64(void) {
    int line = func_0208bde0(data_ov004_02293bd0, 29);
    int top = 0x34 - func_0208bd88(data_ov004_02293bd0, 29);
    int rowY;
    int i;
    int x;
    int y;

    if (data_ov004_02293bd4->logo != 0) {
        if (line == 0) {
            x = 0x26;
        } else {
            x = 0x100;
        }
        SetSpritePosition(data_ov004_02293bd4->logo, x, top);
    }

    rowY = top;
    for (i = 0; i < 5; i++) {
        GetSpritePosition(data_ov004_02293bd4->sprites[i], (u32 *)&x, (u32 *)&y);
        SetSpritePosition(data_ov004_02293bd4->sprites[i], x, rowY);
        rowY += 29;
    }

    if (line <= 2) {
        GetSpritePosition(data_ov004_02293bd4->sprites[5], (u32 *)&x, (u32 *)&y);
        SetSpritePosition(data_ov004_02293bd4->sprites[5], x, top + (2 - line) * 29);
    } else {
        SetSpritePosition(data_ov004_02293bd4->sprites[5], 0x100, 0);
    }

    if (line >= 2 && line <= 6) {
        GetSpritePosition(data_ov004_02293bd4->sprites[6], (u32 *)&x, (u32 *)&y);
        SetSpritePosition(data_ov004_02293bd4->sprites[6], x, top + (6 - line) * 29);
    } else {
        SetSpritePosition(data_ov004_02293bd4->sprites[6], 0x100, 0);
    }

    data_ov004_02293bd4->scrolled = 1;
}
