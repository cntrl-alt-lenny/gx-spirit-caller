#include "ov004_wifi.h"

BOOL Ov004_IsKeyPressed(int keys) {
    return keys == (keys & gOv004_Input->keyDown);
}
