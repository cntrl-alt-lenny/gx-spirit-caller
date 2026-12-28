#include "game/ov002_card_info.h"

enum { TYPE_CHOICE = 7, ICON_TILES = 0x2140, ICON_SIZE = 0x100 };

extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern char *GraphicsFile_GetBackgroundTiles(struct GraphicsFile *file);
extern void Vram_LoadSubBg0Tiles(void *src, int offset, unsigned int size);
extern void Task_Invoke(void *block);
extern char gOv002_AttributeIconsPath[];
extern char gOv002_CardTypeIconPath[];

/* Loads the icon for what was declared with a card: an attribute from 1 on, or TYPE_CHOICE plus a
 * monster type. unkC is the choice whose icon is loaded already. */
void Ov002_LoadCounterChoiceIcon(Ov002CardInfo *info, int choice) {
    void *file;
    void *tiles;
    int iconIndex;

    if (choice == 0 || info->unkC == choice) {
        return;
    }
    info->unkC = choice;
    file = File_Load(choice < TYPE_CHOICE ? gOv002_AttributeIconsPath : gOv002_CardTypeIconPath, 4,
            0);
    iconIndex = choice < TYPE_CHOICE ? choice - 1 : choice - (TYPE_CHOICE + 1);
    tiles = GraphicsFile_GetBackgroundTiles(file);
    Vram_LoadSubBg0Tiles((char *)tiles + iconIndex * ICON_SIZE, ICON_TILES, ICON_SIZE);
    Task_Invoke(file);
}
