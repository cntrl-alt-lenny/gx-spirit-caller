#include "../game/ov002_card_info.h"

extern char gOv002_AttributeIconsPath[];
extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern char *GraphicsFile_GetBackgroundTiles(struct GraphicsFile *file);
extern void Vram_LoadSubBg0Tiles(void *a, int b, unsigned int c);
extern void Memory_Free(void *block);

void Ov002_LoadCardAttributeIcon(Ov002CardInfo *info, int attribute) {
    void *task;
    void *base;
    if (attribute == 0 || info->attributeIcon == attribute) {
        return;
    }
    info->attributeIcon = attribute;
    task = File_Load(gOv002_AttributeIconsPath, 4, 0);
    base = GraphicsFile_GetBackgroundTiles(task);
    Vram_LoadSubBg0Tiles((char *)base + ((attribute - 1) << 8), 0x2040, 0x100);
    Memory_Free(task);
}
