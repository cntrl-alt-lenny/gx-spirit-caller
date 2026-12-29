#include "../game/ov002_card_info.h"

extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern char *GraphicsFile_GetBackgroundTiles(struct GraphicsFile *file);
extern void Vram_LoadSubBg0Tiles(void *a, int b, unsigned int c);
extern void Memory_Free(void *block);
extern char gOv002_CardTypeIconPath[];

void Ov002_LoadCardTypeIcon(Ov002CardInfo *info, int kind) {
    void *task;
    void *tiles;
    if (kind == 0 || info->typeOrSpellTrapIcon == kind) {
        return;
    }
    info->typeOrSpellTrapIcon = kind;
    task = (void *)File_Load(gOv002_CardTypeIconPath, 4, 0);
    tiles = GraphicsFile_GetBackgroundTiles(task);
    Vram_LoadSubBg0Tiles((char *)tiles + (kind - 1) * 0x100, 0x1f40, 0x100);
    Memory_Free(task);
}
