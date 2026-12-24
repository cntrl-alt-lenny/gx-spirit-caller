#include "ov004_wifi.h"

/* Returns FALSE if there was none. */
int Ov004_CloseTopMessage(void) {
    if (!gOv004_TopMessageOpen) {
        return FALSE;
    }
    Ov004_FreeDisplayCanvas(UI_TOP);
    gOv004_TopMessageOpen = FALSE;
    return TRUE;
}
