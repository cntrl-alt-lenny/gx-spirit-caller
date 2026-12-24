#include "ov004_wifi.h"

/* False only while the bar slides out. An open or absent bar returns true. */
int Ov004_IsButtonBarNotClosing(void) {
    if (gOv004_ButtonBar == 0) {
        return TRUE;
    }
    return gOv004_ButtonBar->closing == 0;
}
