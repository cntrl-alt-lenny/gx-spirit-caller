#include "../game/ov002_card_info.h"

enum { TYPE_CHOICE = 7, ICON_TILES = 0x2140, ICON_SIZE = 0x100 };

extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern char *GraphicsFile_GetBackgroundTiles(struct GraphicsFile *file);
extern void Vram_LoadSubBg0Tiles(void *a, int b, unsigned int c);
extern void Memory_Free(void *block);
extern char gOv002_AttributeIconsPath[];
extern char gOv002_CardTypeIconPath[];

/* The cached choice code is an attribute below TYPE_CHOICE, otherwise a monster type. */
void Ov002_LoadCounterChoiceIcon(Ov002CardInfo *info, int choice) {
    void *file;
    void *tiles;
    int iconIndex;

    int *cachedChoice = &info->unkC;

    if (choice == 0 || *cachedChoice == choice) {
        return;
    }
    *cachedChoice = choice;
    file = File_Load(choice < TYPE_CHOICE ? gOv002_AttributeIconsPath : gOv002_CardTypeIconPath, 4,
            0);
    iconIndex = choice < TYPE_CHOICE ? choice - 1 : choice - (TYPE_CHOICE + 1);
    tiles = GraphicsFile_GetBackgroundTiles(file);
    Vram_LoadSubBg0Tiles((char *)tiles + iconIndex * ICON_SIZE, ICON_TILES, ICON_SIZE);
    Memory_Free(file);
}
