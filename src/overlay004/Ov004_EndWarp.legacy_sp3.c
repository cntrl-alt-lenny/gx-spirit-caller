#include "ov004_wifi.h"

extern int Ov004_StopWarpClient(void);

void Ov004_EndWarp(void) {
    if (Ov004_StopWarpClient() != 1) {
        OS_HaltForever();
    }
    Ov004_FreeAndClear(&gOv004_WarpStatus);
}
