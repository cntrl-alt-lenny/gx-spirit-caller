/* Apply tile and palette offsets before copying the requested rows to the layer. */
#include "../game/graphics_file.h"
#include <nitro/os_cache.h>

extern unsigned int _u32_div_f(unsigned int a, unsigned int b);
extern void GraphicsLoad_CopyMap(const void *src, int layer, unsigned int target, unsigned int size);

void GraphicsLoad_WriteMap(GraphicsLoadRequest *load, BackgroundBlock *block) {
    union {
        u16 *tiles;
        unsigned int *wide;
    } map;
    u16 *src = block->map;
    u16 *scratch;
    int paletteShift;
    int firstTile;
    int row;
    int entryBytes, stride;

    if (block->mapSize == 0) {
        return;
    }
    scratch = (u16 *)Memory_AllocForGroup(0x2000, 4, 0);
    paletteShift = load->largePalette ? 9 : 5;
    map.tiles = src;
    DC_FlushRange(src, block->mapSize);
    firstTile = _u32_div_f(load->tileOffset, (load->largePalette + 1) << 5);
    if (load->packedMap) {
        int i;

        for (i = 0; i < (load->mapWidth * load->mapHeight + 1) / 2; i++) {
            scratch[i] = (unsigned char)(firstTile + src[i * 2]) | ((unsigned char)(firstTile +
                src[i * 2 + 1]) << 8);
        }
        src = scratch;
    } else if (block->entrySize == 4) {
        int i;

        for (i = 0; i < load->mapWidth * load->mapHeight; i++) {
            scratch[i] = ((load->paletteOffset >> paletteShift) << 12) + (((firstTile +
                map.wide[i]) & 0x3ff) | (unsigned short)(map.wide[i] >>
                16));
        }
        src = scratch;
    } else if (firstTile | load->paletteOffset) {
        int i;

        for (i = 0; i < load->mapWidth * load->mapHeight; i++) {
            scratch[i] = firstTile + src[i] + ((load->paletteOffset >> paletteShift) << 12);
        }
        src = scratch;
    }
    if (!load->useArea) {
        load->right = (unsigned char)load->mapWidth;
        load->bottom = (unsigned char)load->mapHeight;
    }
    if (load->mapWidth == 32 && !load->useArea) {
        GraphicsLoad_CopyMap(src, load->layer, load->map, load->mapHeight * (load->mapWidth * 2));
    } else {
        entryBytes = 2;
        stride = 32;
        if (load->packedMap) {
            entryBytes = 1;
            stride = load->width;
        }
        for (row = 0; row < load->bottom - load->top; row++) {
            GraphicsLoad_CopyMap((void *)((u32)src + entryBytes * (block->width * (row +
                load->top) + load->left)), load->layer, load->map + entryBytes * (stride * (row +
                load->y) + load->x), entryBytes * (load->right - load->left));
        }
    }
    Memory_FreeBlock(scratch);
}
