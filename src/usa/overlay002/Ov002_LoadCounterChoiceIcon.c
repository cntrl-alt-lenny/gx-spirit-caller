#include "game/ov002_card_info.h"

extern void *File_Load(void *path, int alignment, int group);
extern void *GraphicsFile_GetBackgroundTiles(void *file);
extern void func_0208f838(void *dst, int a, int b);
extern void Task_Invoke(void *block);
extern char data_ov002_022cc3dc[];
extern char data_ov002_022cc3a4[];

void Ov002_LoadCounterChoiceIcon(Ov002CardInfo *info, int choice) {
    void *task;
    void *base;
    int iconIndex;

    if (choice == 0 || info->unkC == choice) {
        return;
    }
    info->unkC = choice;
    task = File_Load(choice < 7 ? data_ov002_022cc3dc : data_ov002_022cc3a4, 4, 0);
    iconIndex = (choice < 7) ? (choice - 1) : (choice - 8);
    base = GraphicsFile_GetBackgroundTiles(task);
    func_0208f838((char *)base + iconIndex * 256, 0x2140, 0x100);
    Task_Invoke(task);
}
