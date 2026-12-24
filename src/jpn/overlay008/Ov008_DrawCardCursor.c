#include "../game/ov008_core.h"

/* The frame around a small card at x, y. */
void Ov008_DrawCardCursor(int x, int y) {
    Sprite sprite;

    sprite.attr01 = ATTR01_X(x - 2) | (ATTR01_Y(y - 2) | ATTR01_32X32);
    sprite.attr2 = TILE_CARD_CURSOR;
    COPY_SPRITE(&sprite);
}
