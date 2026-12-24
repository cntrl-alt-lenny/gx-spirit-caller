#include "ov004_wifi.h"

/* The connection being edited. */
WifiProfile *Ov004_GetProfile(void) {
    return &gOv004_Settings->current;
}
