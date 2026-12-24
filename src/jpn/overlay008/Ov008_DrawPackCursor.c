#include "../game/ov008_core.h"

/* The frame around a pack of 64 x 80 pixels at x, y: one large sprite and two under it. */
void Ov008_DrawPackCursor(int x, int y) {
    Sprite sprite;
    int i;

    sprite.attr01 = ATTR01_X(x - 1) | (ATTR01_Y(y - 1) | ATTR01_64X64);
    sprite.attr2 = TILE_PACK_CURSOR;
    COPY_SPRITE(&sprite);
    for (i = 0; i < 2; i++) {
        sprite.attr01 = (ATTR01_Y(y + 63) | ATTR01_32X16) | ATTR01_X(x - 1 + i * 32);
        sprite.attr2 = TILE_PACK_CURSOR + 16 + i * 2;
        COPY_SPRITE(&sprite);
    }
}
