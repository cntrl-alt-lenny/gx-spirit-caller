#include "ov004_wifi.h"

void Ov004_RunWarpStep3(void) {
    OS_Sleep(10);
    Ov004_CheckWarpStep3();
    Ov004_ReadWarpStep3Input();
    Ov004_UpdateWarpStep3();
    Ov004_HandleWarpStep3Answer();
}
