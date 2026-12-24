#include "ov004_wifi.h"

void Ov004_SendPalettes(UiTask *task, void *arg) {
    MIi_CpuCopy16(gOv004_PaletteCopy.src, (void *)PALETTES, 16 * PALETTE_SIZE);
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
}
