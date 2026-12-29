#include "../game/background_load.h"
#include "../game/ov002_card_list_sprite.h"

extern void *File_Load(const char *path, int alignment, int group);
extern void Memory_Free(void *block);

/* Loads the card list's 14 sprite files at their tile offsets, without palettes. */
void Ov002_LoadCardListSprites(void *menu) {
    GraphicsLoadRequest load;
    unsigned int i;

    for (i = 0; i < 14; i++) {
        GraphicsLoad_Init(&load);
        load.file = File_Load(gOv002_CardListSpriteFiles[i].path, 4, 0);
        load.flags = (load.flags & ~0xf) | 9;
        load.tileOffset = gOv002_CardListSpriteFiles[i].tileOffset;
        load.paletteOffset = -1;
        GraphicsLoad_Run(&load);
        Memory_Free(load.file);
    }
}
