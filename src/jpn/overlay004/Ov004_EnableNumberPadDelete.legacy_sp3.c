#include "ov004_wifi.h"

void Ov004_EnableNumberPadDelete(u8 value) {
    gOv004_NumberPad->canDelete = value;
}
