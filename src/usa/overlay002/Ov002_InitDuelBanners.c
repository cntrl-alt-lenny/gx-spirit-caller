#include "../game/ov002_banner.h"
#include "../game/scene2d.h"

extern char gOv002_DuelBannerBgPath[];
extern char gOv002_DuelBannerSpritesPath[];

/* The halfword of layer and useExtendedPalette. */
#define LAYER_BITS(load) (*(&(load).spriteCount + 1))

/* No banner is shown yet. Loads one file for two background layers and one for the sprites. */
void Ov002_InitDuelBanners(Ov002Banner *banner) {
    GraphicsLoadRequest first;
    GraphicsLoadRequest second;
    void *task;
    unsigned int flags;

    banner->mode = BANNER_NONE;
    banner->index = 0;
    banner->step = 0;
    task = File_Load(gOv002_DuelBannerBgPath, 4, 0);
    GraphicsLoad_Init(&first);
    first.file = task;
    first.map = -1;
    first.tileOffset = -1;
    first.layer = LAYER_DB_BG2;
    first.useExtendedPalette = 1;
    first.extendedSlot = 2;
    first.paletteOffset = 0x200;
    GraphicsLoad_Run(&first);
    GraphicsLoad_Init(&first);
    first.map = -1;
    first.tileOffset = -1;
    first.layer = LAYER_DB_BG3;
    first.useExtendedPalette = 1;
    first.extendedSlot = 3;
    first.file = task;
    first.paletteOffset = 0x200;
    GraphicsLoad_Run(&first);
    Memory_Free(first.file);
    task = File_Load(gOv002_DuelBannerSpritesPath, 4, 0);
    GraphicsLoad_Init(&second);
    /* second.layer = LAYER_DB_OBJ, with the read before the other stores as in the original. */
    flags = LAYER_BITS(second);
    second.map = -1;
    second.tileOffset = -1;
    LAYER_BITS(second) = (flags & ~0xf) | LAYER_DB_OBJ;
    second.useExtendedPalette = 1;
    second.extendedSlot = 0;
    second.file = task;
    second.paletteOffset = 0xe00;
    GraphicsLoad_Run(&second);
    Memory_Free(second.file);
}
