#include "ov004_wifi.h"

/* Loads one palette of the lower screen's layers in the next vertical blank. The source has to stay
 * until then. */
UiTask *Ov004_LoadPalette(const void *palettes, int from, int to) {
    gOv004_PaletteCopy.src = (const u8 *)palettes + from * PALETTE_SIZE;
    gOv004_PaletteCopy.dst = (void *)(to * PALETTE_SIZE + PALETTES);
    return Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendPalette, 0, UI_TASK_PRIORITY);
}
