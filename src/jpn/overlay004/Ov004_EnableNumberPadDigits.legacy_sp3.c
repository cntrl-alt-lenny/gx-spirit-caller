#include "ov004_wifi.h"

void Ov004_EnableNumberPadDigits(u8 value) {
    gOv004_NumberPad->canType = value;
}
