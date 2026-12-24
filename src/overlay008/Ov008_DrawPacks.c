#include "game/ov008_core.h"

/* The packs on the screen with the sign for new ones, the stock and the number of ordered copies.
 * A pack that is sold out is darker. */
void Ov008_DrawPacks(void) {
    int x, i, width, columns;
    Sprite sprite;

    columns = gOv008_Shop.packCount;
    if ((u32)columns > COLUMNS) {
        columns = COLUMNS;
    }
    x = 240 / (columns * 2);
    i = 0;
    if (columns > 0) {
        width = x * 2;
        do {
            int slot = (int)gOv008_PackList.first % LIST_SLOTS + i;
            int look, count;

            if (slot > LIST_SLOTS - 1) {
                slot -= LIST_SLOTS;
            }
            sprite.attr2 = (slot * 16 + TILE_PACKS) | ATTR2_PRIORITY(1);
            sprite.attr01 = ATTR01_X(x - 8) | (ATTR01_32X64 | ATTR01_256_COLOURS | ATTR01_Y(36));
            COPY_SPRITE(&sprite);
            if (gOv008_Shop.packs[gOv008_PackList.first + i].stock == 0) {
                sprite.attr01 = ATTR01_X(x - 8)
                    | (ATTR01_32X64 | ATTR01_256_COLOURS | ATTR01_WINDOW | ATTR01_Y(36));
                sprite.attr2 = TILE_PACKS | ATTR2_PRIORITY(1);
                COPY_SPRITE(&sprite);
            }
            Ov008_DrawNewSign(x - 8, 21, gOv008_Shop.packs[gOv008_PackList.first + i].state);
            {
                u32 stock = gOv008_Shop.packs[gOv008_PackList.first + i].stock;

                if (stock > 15) {
                    look = 0;
                } else if (stock != 0) {
                    look = 1;
                } else {
                    look = 2;
                }
                Ov008_DrawStock(x - 7, 104, stock, look);
            }
            count = Ov008_CountBits(gOv008_Shop.packs[gOv008_PackList.first + i].ordered[0]);
            count += Ov008_CountBits(gOv008_Shop.packs[gOv008_PackList.first + i].ordered[1]);
            if (count > 0) {
                Ov008_DrawOrderedCount(x + 14, 90, count);
            }
            x += width;
            i++;
        } while (i < columns);
    }
    {
        int language = data_02104f4c.language;

        if (language != 0) {
            language--;
        }
        for (i = 0; i < 2; i++) {
            NNS_G2dTickCellAnimation(gOv008_Shop.spriteSets[SPRITES_BUTTONS]
                .sprites[language * 2 + i + ANIMATION_NEW], ONE_FRAME);
        }
    }
}
