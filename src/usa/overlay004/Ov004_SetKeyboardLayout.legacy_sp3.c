#include "ov004_wifi.h"

void Ov004_SetKeyboardLayout(int mode) {
    int i;
    int first;
    int second;

    first = 0;
    second = 0;

    gOv004_Keyboard->layout = mode;
    for (i = 0; i < 4; i++) {
        Ov004_PlaceKeyboardRow(mode, i, gOv004_KeyCorners[i * 12].y);
    }
    if (mode == 2) {
        first = 1;
    } else if (mode == 1) {
        second = 1;
    }
    Ov004_SetKeyLit(0x2f, first);
    Ov004_SetKeyLit(0x30, second);
}
