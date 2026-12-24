#include "ov004_wifi.h"

void Ov004_RunWarpDone(void) {
    Ov004_CountWarpDoneFrames();
    Ov004_UpdateWarpDone();
}
