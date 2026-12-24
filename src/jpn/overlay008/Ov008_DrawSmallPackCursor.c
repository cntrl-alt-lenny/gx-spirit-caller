#include "../game/ov008_core.h"

/* The frame around a small pack at x, y. */
void Ov008_DrawSmallPackCursor(int x, int y) {
    Sprite sprite;

    sprite.attr01 = (ATTR01_Y(y - 1) | ATTR01_32X32) | ATTR01_X(x - 1);
    sprite.attr2 = TILE_SMALL_PACK_CURSOR;
    COPY_SPRITE(&sprite);
    sprite.attr01 = (ATTR01_Y(y + 31) | ATTR01_32X16) | ATTR01_X(x - 1);
    sprite.attr2 = TILE_SMALL_PACK_CURSOR + 4;
    COPY_SPRITE(&sprite);
}
