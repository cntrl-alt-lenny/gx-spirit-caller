#include "ov004_wifi.h"

void Ov004_EnableDelete(u8 value) {
    gOv004_Keyboard->canDelete = value;
}
