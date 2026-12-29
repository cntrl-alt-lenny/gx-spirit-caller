#include "../game/background_load.h"

extern char gOv002_DeckPilePath[];
extern char gOv002_PileDigitsPath[];
extern void *File_Load(const char *path, int alignment, int group);
extern void Memory_Free(void *block);

/* Loads the sprites of the deck pile and of the digits shown with the piles. */
void Ov002_LoadPileSprites(void) {
    GraphicsLoadRequest icons;

    void *iconFile = File_Load(gOv002_DeckPilePath, 4, 0);
    GraphicsLoad_Init(&icons);
    int iconFlags = icons.flags;
    icons.file = iconFile;
    icons.flags = (iconFlags & ~0xf) | 9;
    icons.tileOffset = 0x800;
    icons.paletteOffset = 0x40;
    GraphicsLoad_Run(&icons);
    Memory_Free(iconFile);
    GraphicsLoadRequest digits;
    void *digitFile = File_Load(gOv002_PileDigitsPath, 4, 0);
    GraphicsLoad_Init(&digits);
    int digitFlags = digits.flags;
    digits.tileOffset = 0x3600;
    digits.file = digitFile;
    digits.flags = (digitFlags & ~0xf) | 9;
    digits.paletteOffset = 0xa0;
    GraphicsLoad_Run(&digits);
    Memory_Free(digitFile);
}
