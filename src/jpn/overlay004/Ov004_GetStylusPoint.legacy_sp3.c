#include "ov004_wifi.h"

/* Returns FALSE and the last point if the stylus is not on the screen. */
BOOL Ov004_GetStylusPoint(UiPoint *out) {
    if (!gOv004_Input->penHeld) {
        *out = gOv004_Input->lastPoint;
        return FALSE;
    }
    *out = gOv004_Input->point;
    return TRUE;
}
