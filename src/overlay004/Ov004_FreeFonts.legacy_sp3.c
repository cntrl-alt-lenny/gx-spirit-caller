#include "ov004_wifi.h"

void Ov004_FreeFonts(void) {
    int i;

    for (i = 0; i < 2; i++) {
        Ov004_FreeFile(gOv004_Text->fontFiles[i]);
    }
    Ov004_FreePool(gOv004_Text->pool);
    Ov004_FreeAndClear(&gOv004_Text);
}
