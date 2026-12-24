#include "ov004_wifi.h"

/* UI_BAR_NONE as long as no button was pressed. */
int Ov004_GetBarResult(void) {
    return gOv004_ButtonBar->result;
}
