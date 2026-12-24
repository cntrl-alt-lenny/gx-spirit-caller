#include "ov004_wifi.h"

void Ov004_FreeSettings(void) {
    Ov004_FreeAndClear(&gOv004_Settings);
}
