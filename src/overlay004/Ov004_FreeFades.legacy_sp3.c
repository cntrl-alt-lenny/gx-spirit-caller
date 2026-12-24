#include "ov004_wifi.h"

void Ov004_FreeFades(void) {
    Ov004_FreeAndClear(&gOv004_Fades);
}
