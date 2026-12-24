#include "ov004_wifi.h"

/* Has the canvas of a display sent to the screen in the next vertical blank. */
void Ov004_MarkCanvasDirty(UiCanvas *canvas) {
    if (canvas == gOv004_Text->canvases) {
        gOv004_Text->dirty[0] = 1;
    } else {
        gOv004_Text->dirty[1] = 1;
    }
}
