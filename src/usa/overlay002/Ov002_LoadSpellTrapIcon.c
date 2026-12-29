#include "../game/ov002_card_info.h"

extern char gOv002_SpellTrapIconsPath[];
extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern char *GraphicsFile_GetBackgroundTiles(struct GraphicsFile *file);
extern void Vram_LoadSubBg0Tiles(void *a, int b, unsigned int c);
extern void Memory_Free(void *block);

void Ov002_LoadSpellTrapIcon(Ov002CardInfo *info, int icon) {
    void *task;
    void *base;
    if (icon == 0 || info->typeOrSpellTrapIcon == icon + 21) {
        return;
    }
    info->typeOrSpellTrapIcon = icon + 21;
    task = File_Load(gOv002_SpellTrapIconsPath, 4, 0);
    base = GraphicsFile_GetBackgroundTiles(task);
    Vram_LoadSubBg0Tiles((char *)base + ((icon - 1) << 8), 0x1f40, 0x100);
    Memory_Free(task);
}
