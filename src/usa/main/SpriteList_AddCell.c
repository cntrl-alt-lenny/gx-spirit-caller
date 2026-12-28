#include "../game/sprite_list.h"
#include <nitro/mi.h>

/* Convert byte offsets to tile and palette numbers. The list reverses insertion
 * order, so start with the last part of the cell. */
Sprite *SpriteList_AddCell(int engine, const void *cell, int *position, u16 affine, int doubleSize,
    void *matrix, int order, int priority, int pictureOffset, int paletteOffset, int mode,
    int mosaic) {
    int shift;
    int baseTile;
    Sprite *result;
    int count;
    int i;
    int palette;
    /* Keep these offsets as pointers until use for the original register order. */
    void *tile = (void *)pictureOffset;
    void *colours = (void *)paletteOffset;

    shift = Layer_GetSpriteMapping(Layer_GetSpriteLayer(engine)) + 5;
    baseTile = (int)tile;
    if ((int)colours >= 0x200) {
        palette = (int)colours >> 9;
    } else {
        palette = (int)colours >> 5;
    }
    count = NNS_G2dMakeCellToOams(gSpriteListOamBuffer, 32, cell, matrix, position, affine, doubleSize);
    for (i = 0; i < count; i++) {
        result = SpriteList_Add(engine, order);
        MIi_CpuCopy16(&gSpriteListOamBuffer[count - i - 1], result, SPRITE_SIZE);
        result->tile += baseTile >> shift;
        result->palette += palette;
        result->priority = priority;
        result->mosaic = mosaic;
        result->mode = mode;
    }
    return result;
}
