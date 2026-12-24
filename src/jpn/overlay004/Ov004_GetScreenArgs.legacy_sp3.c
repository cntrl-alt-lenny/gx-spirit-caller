#include "ov004_wifi.h"

/* What the screen before handed over; either pointer may be 0. */
void Ov004_GetScreenArgs(int *first, int *second) {
    if (first != 0) {
        *first = gOv004_ScreenArgs.args[0];
    }
    if (second != 0) {
        *second = gOv004_ScreenArgs.args[1];
    }
}
