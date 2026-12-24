#include "ov004_wifi.h"

void Ov004_EnableTyping(u8 value) {
    gOv004_Keyboard->canType = value;
}
