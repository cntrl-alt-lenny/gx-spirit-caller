#include "game/ov002_card_info.h"

extern char data_ov002_022cc3c0[];
extern void *File_Load(void *path, int alignment, int group);
extern void *GraphicsFile_GetBackgroundTiles(void *file);
extern void func_0208f838(void *a, int b, unsigned int c);
extern void Task_Invoke(void *block);

void Ov002_LoadSpellTrapIcon(Ov002CardInfo *info, int icon) {
    void *task;
    void *base;
    if (icon == 0 || info->typeOrSpellTrapIcon == icon + 21) {
        return;
    }
    info->typeOrSpellTrapIcon = icon + 21;
    task = File_Load(data_ov002_022cc3c0, 4, 0);
    base = GraphicsFile_GetBackgroundTiles(task);
    func_0208f838((char *)base + ((icon - 1) << 8), 0x1f40, 0x100);
    Task_Invoke(task);
}
