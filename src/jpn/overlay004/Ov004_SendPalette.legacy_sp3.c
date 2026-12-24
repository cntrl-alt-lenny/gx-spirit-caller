#include "ov004_wifi.h"

void Ov004_SendPalette(UiTask *task, void *arg) {
    MIi_CpuCopy16(gOv004_PaletteCopy.src, gOv004_PaletteCopy.dst, PALETTE_SIZE);
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
}
