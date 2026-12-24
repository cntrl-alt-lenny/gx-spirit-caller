#include "ov004_wifi.h"

int Ov004_GetWhState(void) {
    return gOv004_WhWork->phase;
}
