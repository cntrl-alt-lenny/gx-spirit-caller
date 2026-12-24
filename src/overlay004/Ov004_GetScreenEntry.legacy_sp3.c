#include "ov004_wifi.h"

/* What the screen before said about the steps and the button bar; either pointer may be 0. */
void Ov004_GetScreenEntry(int *steps, int *bar) {
    if (steps) {
        *steps = gOv004_ScreenArgs.entry[0];
    }
    if (bar) {
        *bar = gOv004_ScreenArgs.entry[1];
    }
}
