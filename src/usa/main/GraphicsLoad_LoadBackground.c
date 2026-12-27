/* Split a map crossing a 32-tile boundary into up to four rectangles. */
#include "../game/graphics_file.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

extern void GraphicsLoad_WriteMap(BackgroundLoad *load, BackgroundBlock *block);
extern int GraphicsLoad_GetMapBlockOffset(BackgroundLoad *load, int x, int y);
extern void func_0208f5c8(void *src, int offset, u32 size);
extern void GX_LoadBG3Char(void *src, int offset, u32 size);
extern void func_0208f698(void *src, int offset, u32 size);
extern void GX_LoadBG2Char(void *src, int offset, u32 size);
extern void GXS_LoadBG1Char(void *src, int offset, u32 size);
extern void GX_LoadBG1Char(void *src, int offset, u32 size);
extern void func_0208f838(void *src, int offset, u32 size);
extern void func_0208f8a0(void *src, int offset, u32 size);
extern void func_0208f908(void *src, int offset, u32 size);
extern void func_0208f9d8(void *src, int offset, u32 size);
extern void GX_LoadBG2Scr(void *src, int offset, u32 size);

int GraphicsLoad_LoadBackground(BackgroundLoad *load, BackgroundBlock *block) {
    int size;
    u16 *data;

    data = block->map;
    size = (block->mapSize + 3) & ~3;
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
            BackgroundLoad area = *load;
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
            BackgroundLoad area = *load;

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
        DC_FlushRange((char *)data + size, block->tileSize);
        if (block->format >= 10) {
            switch (load->layer) {
            case 2:
                GX_LoadBG2Scr((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 3:
                GX_LoadBG3Scr((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 7:
                func_0208f9d8((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 8:
                func_0208f908((char *)data + size, load->tileOffset, block->tileSize);
                break;
            }
        } else {
            switch (load->layer) {
            case 0:
                func_0208f8a0((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 1:
                GX_LoadBG1Char((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 2:
                GX_LoadBG2Char((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 3:
                GX_LoadBG3Char((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 5:
                func_0208f838((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 6:
                GXS_LoadBG1Char((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 7:
                func_0208f698((char *)data + size, load->tileOffset, block->tileSize);
                break;
            case 8:
                func_0208f5c8((char *)data + size, load->tileOffset, block->tileSize);
                break;
            }
        }
    }
    return 0;
}
