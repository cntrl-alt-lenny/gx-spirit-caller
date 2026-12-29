#include "ov004_wifi.h"
#include <nitro/g2.h>

/* Stop the upload task, clear main BG0 tiles using the chosen size and free the character
 * buffer. */
void Ov004_FreeCanvas(UiCanvas *canvas) {
    Ov004_RemoveTaskNow(UI_TASKS_VBLANK, canvas->task);
    if (canvas == &gOv004_Text->canvases[0]) {
        MIi_CpuClear16(0, G2_GetBG0CharPtr(),
                       gOv004_CanvasSizes[0].width * gOv004_CanvasSizes[0].height * TILE_SIZE);
    } else {
        MIi_CpuClear16(0, G2_GetBG0CharPtr(),
                       gOv004_CanvasSizes[1].width * gOv004_CanvasSizes[1].height * TILE_SIZE);
    }
    Ov004_FreeAndClear(&canvas->chars);
}
