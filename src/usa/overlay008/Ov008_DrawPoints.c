#include "../game/ov008_core.h"

/* Draws a number of points with the sign for them: x is that of the sign, on the right. */
void Ov008_DrawPoints(int x, int y, int points, int palette) {
    Sprite sprite;

    if (points > 9999999) {
        points = 9999999;
    }
    sprite.attr01 = ATTR01_Y(y) | ATTR01_16X16 | ATTR01_X(x);
    sprite.attr2 = TILE_POINTS_SIGN | ATTR2_PRIORITY(1) | ATTR2_PALETTE(palette);
    COPY_SPRITE(&sprite);
    x -= 14;
    do {
        sprite.attr01 = ATTR01_Y(y) | ATTR01_16X16 | ATTR01_X(x);
        sprite.attr2 = ((points % 10) + TILE_POINTS_DIGITS) | ATTR2_PRIORITY(1)
            | ATTR2_PALETTE(palette);
        COPY_SPRITE(&sprite);
        points /= 10;
        x -= 11;
    } while (points > 0);
}
