#include "ov004_wifi.h"

void Ov004_RunWarpStep1(void) {
    OS_Sleep(10);
    Ov004_CheckWarpStep1();
    Ov004_ReadWarpStep1Input();
    Ov004_UpdateWarpStep1();
    Ov004_HandleWarpStep1Answer();
}
