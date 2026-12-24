#include "ov004_wifi.h"

void Ov004_SetScreenEntry(int steps, int bar) {
    gOv004_ScreenArgs.entry[0] = steps;
    gOv004_ScreenArgs.entry[1] = bar;
}
