#include "ov004_wifi.h"

void Ov004_RunWarpStep2(void) {
    OS_Sleep(10);
    Ov004_CheckWarpStep2();
    Ov004_ReadWarpStep2Input();
    Ov004_UpdateWarpStep2();
    Ov004_HandleWarpStep2Answer();
}
