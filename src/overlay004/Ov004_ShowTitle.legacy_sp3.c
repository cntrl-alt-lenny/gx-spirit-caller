#include "ov004_wifi.h"

/* Shows a title at the top of the lower screen. */
void Ov004_ShowTitle(int title) {
    void *file;

    file = Ov004_LoadFile(Ov004_GetLanguagePath(gOv004_TitlePaths[title]), 0, 4);
    MIi_CpuCopyFast(file, gOv004_Title, TITLE_SIZE);
    Ov004_FreeFile(file);
    Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendTitle, 0, UI_TASK_PRIORITY);
}
