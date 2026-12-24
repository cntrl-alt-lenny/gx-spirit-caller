#include "ov004_wifi.h"

void Ov004_FreeMessageFiles(void) {
    Ov004_FreeAndClear(&gOv004_MessageFiles);
}
