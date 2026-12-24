#include "ov004_wifi.h"

void Ov004_HideCursor(void) {
    int i;

    for (i = 0; i < CURSOR_PARTS; i++) {
        if (gOv004_Cursor[i] != 0) {
            Ov004_FreeSprite(gOv004_Cursor[i]);
            gOv004_Cursor[i] = 0;
        }
    }
}
