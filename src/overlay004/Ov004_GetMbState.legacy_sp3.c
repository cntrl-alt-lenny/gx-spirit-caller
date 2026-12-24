#include "ov004_wifi.h"

u16 Ov004_GetMbState(void) {
    return gOv004_MbWork->status.state;
}
