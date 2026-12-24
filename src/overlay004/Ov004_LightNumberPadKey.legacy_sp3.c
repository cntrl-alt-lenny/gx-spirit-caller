#include "ov004_wifi.h"

void Ov004_LightNumberPadKey(int index) {
    if (index == gOv004_NumberPad->lit) {
        return;
    }
    Ov004_SetNumberPadKeyLit(index, 1);
    Ov004_SetNumberPadKeyLit(gOv004_NumberPad->lit, 0);
    gOv004_NumberPad->lit = index;
}
