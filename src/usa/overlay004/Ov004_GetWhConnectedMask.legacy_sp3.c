#include "ov004_wifi.h"

u16 Ov004_GetWhConnectedMask(void) {
    return gOv004_WhWork->onlineMask;
}
