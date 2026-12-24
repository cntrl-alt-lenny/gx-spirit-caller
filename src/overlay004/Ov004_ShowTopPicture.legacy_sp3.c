#include "ov004_wifi.h"

extern const char *gOv004_TopPicturePaths[];

void Ov004_ShowTopPicture(int picture) {
    gOv004_TopPicture = Ov004_LoadFile(Ov004_GetLanguagePath(gOv004_TopPicturePaths[picture]), 0,
                                       4);
    Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendTopPicture, 0, UI_TASK_PRIORITY);
}
