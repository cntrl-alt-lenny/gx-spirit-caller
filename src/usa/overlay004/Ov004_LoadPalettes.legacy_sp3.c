#include "ov004_wifi.h"

/* Loads all palettes of the lower screen's layers in the next vertical blank. The source has to
 * stay until then. */
void Ov004_LoadPalettes(const void *palette) {
    gOv004_PaletteCopy.src = palette;
    Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendPalettes, 0, UI_TASK_PRIORITY);
}
