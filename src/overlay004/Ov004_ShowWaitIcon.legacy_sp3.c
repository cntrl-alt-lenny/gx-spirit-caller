#include "ov004_wifi.h"

/* Shows the turning dots in the corner: the program is busy. */
void Ov004_ShowWaitIcon(int palette) {
    gOv004_WaitIcon = Ov004_AllocCleared(sizeof(WaitIcon), 4);
    gOv004_WaitIcon->type = palette;
    gOv004_WaitIcon->oam = Ov004_CreateCellEntry(UI_BOTTOM, UI_CELL_WAIT);
    UiOam_SetPriority(gOv004_WaitIcon->oam, 1);
    UiOam_SetPalette(gOv004_WaitIcon->oam, 0, gOv004_WaitIconPalettes.values[palette]);
    UiOam_SetPosition(gOv004_WaitIcon->oam, gOv004_WaitIconPosition.x, gOv004_WaitIconPosition.y);
    gOv004_WaitIcon->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_UpdateWaitIcon, 0,
                                          UI_TASK_PRIORITY);
}
