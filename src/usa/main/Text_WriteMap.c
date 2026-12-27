#include "../game/text.h"

void Text_WriteMap(TextState *text, u16 *map, int firstTile, int palette) {
    u32 row, column;

    for (row = 0; row < text->height; row++) {
        for (column = 0; column < text->width; column++) {
            *map++ = (u16)(firstTile | MAP_PALETTE(palette));
            firstTile++;
        }
        map += MAP_COLUMNS - text->width;
    }
}
