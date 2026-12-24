#include "ov004_wifi.h"

/* False only while the bar slides out. An open or absent bar returns true. */
int Ov004_IsStepBarNotClosing(void) {
    if (gOv004_StepBar == 0) {
        return TRUE;
    }
    return gOv004_StepBar->closing == 0 ? TRUE : FALSE;
}
