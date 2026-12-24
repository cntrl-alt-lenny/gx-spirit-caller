#include "ov004_wifi.h"

void Ov004_FreeCursor(void) {
    Ov004_HideCursor();
    Ov004_FreeAndClear(&gOv004_Cursor);
}
