#include "ov004_wifi.h"

void Ov004_SetScreenArgs(int first, int second) {
    gOv004_ScreenArgs.args[0] = first;
    gOv004_ScreenArgs.args[1] = second;
}
