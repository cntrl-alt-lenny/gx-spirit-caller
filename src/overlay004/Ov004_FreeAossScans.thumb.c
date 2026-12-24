#pragma thumb on
#include "ov004_aoss.h"

/* Frees both scan lists. */
void Ov004_FreeAossScans(void) {
    if (gOv004_AossJoined != 0) {
        Ov004_AossFree(gOv004_AossJoined);
        gOv004_AossJoined = 0;
    }
    if (gOv004_AossScans != 0) {
        Ov004_AossFree(gOv004_AossScans);
        gOv004_AossScans = 0;
    }
}
