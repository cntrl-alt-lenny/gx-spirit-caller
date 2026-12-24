#include "../game/ov008_core.h"

/* Draws the number of ordered copies; x is that of the last digit. A 1 is narrower and a 4 is wider
 * than the other digits. */
void Ov008_DrawOrderedCount(int x, int y, int count) {
    Sprite sprite;
    int unused;     /* gives the stack its size */

    do {
        sprite.attr01 = ATTR01_X(x) | ATTR01_Y(y);
        sprite.attr2 = count % 10 + TILE_COUNT_DIGITS;
        COPY_SPRITE(&sprite);
        if (count % 10 == 4) {
            x--;
        }
        count = count / 10;
        x -= 6;
        if (count % 10 == 4) {
            x--;
        } else if (count % 10 == 1) {
            x++;
        }
    } while (count > 0);
}
