#include "ov004_wifi.h"

BOOL Ov004_IsKeyReleased(int keys) {
    return keys == (keys & gOv004_Input->keyUp);
}
