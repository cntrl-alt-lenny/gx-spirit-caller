#include "ov004_wifi.h"

/* The function that the main loop calls from the next frame on. */
void Ov004_SetScreen(UiScreenFunc screen) {
    gOv004_Screen = screen;
}
