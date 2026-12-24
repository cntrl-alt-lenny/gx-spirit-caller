#include "ov004_wifi.h"

void Ov004_EnableNumberPadNext(u8 value) {
    gOv004_NumberPad->canAdvance = value;
}
