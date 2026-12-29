#include "ov004_wifi.h"

/* Return the stored result, including UI_BAR_SLIDING while the bar opens. */
int Ov004_GetBarResult(void) {
    return gOv004_ButtonBar->result;
}
