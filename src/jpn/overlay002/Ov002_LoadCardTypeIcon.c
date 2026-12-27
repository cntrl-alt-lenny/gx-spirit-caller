#include "game/ov002_card_info.h"

extern int File_Load(void *path, int alignment, int group);
extern void *GraphicsFile_GetBackgroundTiles(void *file);
extern void func_0208f838(void *a, int b, unsigned int c);
extern void Task_Invoke(void *block);
extern char data_ov002_022cc3a4[];

void Ov002_LoadCardTypeIcon(Ov002CardInfo *info, int kind) {
    void *task;
    void *tiles;
    if (kind == 0 || info->typeOrSpellTrapIcon == kind) {
        return;
    }
    info->typeOrSpellTrapIcon = kind;
    task = (void *)File_Load(data_ov002_022cc3a4, 4, 0);
    tiles = GraphicsFile_GetBackgroundTiles(task);
    func_0208f838((char *)tiles + (kind - 1) * 0x100, 0x1f40, 0x100);
    Task_Invoke(task);
}
