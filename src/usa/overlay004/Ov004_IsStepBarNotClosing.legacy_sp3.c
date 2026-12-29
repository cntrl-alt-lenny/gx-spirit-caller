#include "ov004_wifi.h"

/* False throughout closing, including the folding stages. */
int Ov004_IsStepBarNotClosing(void) {
    if (gOv004_StepBar == 0) {
        return TRUE;
    }
    return gOv004_StepBar->closing == 0 ? TRUE : FALSE;
}
