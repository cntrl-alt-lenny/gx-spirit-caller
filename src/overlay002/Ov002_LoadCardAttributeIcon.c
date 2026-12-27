#include "game/ov002_card_info.h"

extern char data_ov002_022cc4d0[];
extern void *File_Load(void *path, int alignment, int group);
extern void *GraphicsFile_GetBackgroundTiles(void *file);
extern void func_0208f920(void *a, int b, unsigned int c);
extern void Task_Invoke(void *block);

void Ov002_LoadCardAttributeIcon(Ov002CardInfo *info, int attribute) {
    void *task;
    void *base;
    if (attribute == 0 || info->attributeIcon == attribute) {
        return;
    }
    info->attributeIcon = attribute;
    task = File_Load(data_ov002_022cc4d0, 4, 0);
    base = GraphicsFile_GetBackgroundTiles(task);
    func_0208f920((char *)base + ((attribute - 1) << 8), 0x2040, 0x100);
    Task_Invoke(task);
}
