/* Split a map crossing a 32-tile boundary into up to four rectangles. */
#include "../game/graphics_file.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

extern void GraphicsLoad_WriteMap(GraphicsLoadRequest *load, BackgroundBlock *block);
extern int GraphicsLoad_GetMapBlockOffset(GraphicsLoadRequest *load, int x, int y);
extern void Vram_LoadSubBg3Tiles(void *src, int offset, u32 size);
extern void GX_LoadBG3Char(const void *src, unsigned int offset, u32 size);
extern void Vram_LoadSubBg2Tiles(void *src, int offset, u32 size);
extern void GX_LoadBG2Char(const void *src, unsigned int offset, u32 size);
extern void GXS_LoadBG1Char(const void *src, unsigned int offset, u32 size);
extern void GX_LoadBG1Char(const void *src, unsigned int offset, u32 size);
extern void Vram_LoadSubBg0Tiles(void *src, int offset, u32 size);
extern void Vram_LoadBg0Tiles(void *src, int offset, u32 size);
extern void Vram_LoadSubBg3Map(void *src, int offset, u32 size);
extern void Vram_LoadSubBg2Map(void *src, int offset, u32 size);
extern void GX_LoadBG2Scr(const void *src, unsigned int offset, u32 size);

int GraphicsLoad_LoadBackground(GraphicsLoadRequest *load, BackgroundBlock *block) {
    int tileStart;
    char *map;

    map = (char *)block->map;
    tileStart = (block->mapSize + 3) & ~3;
    load->format = block->format;
    load->subformat = block->subformat;
    load->mapWidth = (u8)block->width;
    load->mapHeight = (u8)block->height;
    if (block->format != 0) {
        load->largePalette = 1;
    } else {
        load->largePalette = 0;
    }
    if (load->map != -1) {
        if ((load->x < 32 && load->x + (load->right - load->left) >= 32) || (load->y < 32 &&
            load->y + (load->bottom - load->top) >= 32)) {
            GraphicsLoadRequest area = *load;
            int right = 0, bottom = 0;
            int x = load->right - load->left + load->x;
            int y = load->bottom - load->top + load->y;

            if (x >= 32) {
                area.right = (u16)(load->left + 32 - load->x);
                right = area.right;
            }
            if (y >= 32) {
                area.bottom = (u16)(load->top + 32 - load->y);
                bottom = area.bottom;
            }
            GraphicsLoad_WriteMap(&area, block);
            if (x >= 32) {
                area = *load;
                area.left = (u16)right;
                area.x = 0;
                if (y >= 32) {
                    area.bottom = (u16)(load->top + 32 - load->y);
                }
                area.map = GraphicsLoad_GetMapBlockOffset(load, 32, area.y);
                GraphicsLoad_WriteMap(&area, block);
            }
            if (y >= 32) {
                area = *load;
                area.top = (u16)bottom;
                area.x = 0;
                if (x >= 32) {
                    area.right = (u16)(load->left + 32 - load->x);
                }
                area.map = GraphicsLoad_GetMapBlockOffset(load, area.x, 32);
                GraphicsLoad_WriteMap(&area, block);
                if (x >= 32) {
                    area = *load;
                    area.left = (u16)right;
                    area.top = (u16)bottom;
                    area.x = 0;
                    area.y = 0;
                    area.map = GraphicsLoad_GetMapBlockOffset(load, 32, 32);
                    GraphicsLoad_WriteMap(&area, block);
                }
            }
        } else {
            GraphicsLoadRequest area = *load;

            if (!(area.map & 0xfff00000)) {
                area.map = GraphicsLoad_GetMapBlockOffset(load, area.x, area.y);
                if (area.x >= 32) {
                    area.x = area.x - 32;
                }
                if (area.y >= 32) {
                    area.y = area.y - 32;
                }
            }
            GraphicsLoad_WriteMap(&area, block);
        }
    }
    if (load->tileOffset != -1 && !load->keepTiles && block->tileSize != 0) {
        DC_FlushRange(map + tileStart, block->tileSize);
        /* From format 10 on this data goes to where a layer has its map, not its tiles. */
        if (block->format >= 10) {
            switch (load->layer) {
            case LAYER_BG2:
                GX_LoadBG2Scr(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_BG3:
                GX_LoadBG3Scr(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG2:
                Vram_LoadSubBg2Map(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG3:
                Vram_LoadSubBg3Map(map + tileStart, load->tileOffset, block->tileSize);
                break;
            }
        } else {
            switch (load->layer) {
            case LAYER_BG0:
                Vram_LoadBg0Tiles(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_BG1:
                GX_LoadBG1Char(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_BG2:
                GX_LoadBG2Char(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_BG3:
                GX_LoadBG3Char(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG0:
                Vram_LoadSubBg0Tiles(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG1:
                GXS_LoadBG1Char(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG2:
                Vram_LoadSubBg2Tiles(map + tileStart, load->tileOffset, block->tileSize);
                break;
            case LAYER_DB_BG3:
                Vram_LoadSubBg3Tiles(map + tileStart, load->tileOffset, block->tileSize);
                break;
            }
        }
    }
    return 0;
}
