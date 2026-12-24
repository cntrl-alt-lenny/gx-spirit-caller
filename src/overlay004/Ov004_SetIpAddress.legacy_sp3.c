#include "ov004_wifi.h"

void Ov004_SetIpAddress(u8 *src) {
    Ov004_ParseAddress(src, gOv004_Settings->current.data.address);
}
