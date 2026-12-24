#include "ov004_wifi.h"

void Ov004_SetMbState(u16 value) {
    gOv004_MbWork->status.state = value;
}
