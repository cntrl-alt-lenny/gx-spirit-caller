#include "ov004_wifi.h"

void Ov004_LightKey(int a) {
    if (a == gOv004_Keyboard->litKey) {
        return;
    }
    Ov004_SetKeyLit(a, 1);
    Ov004_SetKeyLit(gOv004_Keyboard->litKey, 0);
    gOv004_Keyboard->litKey = a;
}
