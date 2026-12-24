#include "ov004_wifi.h"

void Ov004_RunSystemInfo(void) {
    Ov004_ReadSystemInfoInput();
    Ov004_UpdateSystemInfo();
    Ov004_HandleSystemInfoAnswer();
}
