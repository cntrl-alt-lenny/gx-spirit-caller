#include "ov004_wifi.h"

void Ov004_CloseButtonBar(void) {
    gOv004_ButtonBar->closing = TRUE;
    Ov004_SetTaskFunc(gOv004_ButtonBar->slideTask, Ov004_SlideBarOut);
}
