#include "ov004_wifi.h"

int Ov004_EndWh(void) {
    if (gOv004_WhWork->phase != 1) {
        OS_HaltForever();
    }
    Ov004_SetWhState(3);
    if (WM_End(Ov004_HandleWhEnded) == 2) {
        return 1;
    }
    Ov004_SetWhState(9);
    return 0;
}
