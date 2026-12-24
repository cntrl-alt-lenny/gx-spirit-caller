#include "ov004_wifi.h"

void Ov004_ShowSignalIcon(int type) {
    if (gOv004_SignalIcon != 0) {
        return;
    }
    gOv004_SignalIcon = Ov004_AllocMemory(sizeof(SignalIcon), 4);
    gOv004_SignalIcon->type = type;
    gOv004_SignalIcon->oam = Ov004_CreateCellEntry(UI_BOTTOM, gOv004_SignalIconCells[type][0]);
    UiOam_SetPosition(gOv004_SignalIcon->oam, gOv004_SignalIconPosition.x,
                      gOv004_SignalIconPosition.y);
    UiOam_SetPriority(gOv004_SignalIcon->oam, 2);
    gOv004_SignalIcon->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_UpdateSignalIcon, 0,
                                            UI_TASK_PRIORITY);
}
