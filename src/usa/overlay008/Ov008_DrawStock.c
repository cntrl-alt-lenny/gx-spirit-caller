#include "../game/ov008_core.h"

/* Draws the number of copies in stock in its frame. LOOK is 0 for enough, 1 for few and 2 for
 * none. */
void Ov008_DrawStock(int x, int y, int stock, int look) {
    DRAW_CELL(x, y, look + CELL_STOCK);
    x += 15;
    {
        u32 attributeY = (u8)(y + 1);
        int digits = look * 10 + TILE_STOCK_DIGITS;
        Sprite sprite;

        do {
            sprite.attr01 = ATTR01_X(x) | attributeY;
            sprite.attr2 = stock % 10 + digits;
            COPY_SPRITE(&sprite);
            stock /= 10;
            x -= 5;
        } while (stock > 0);
    }
}
