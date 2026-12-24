#include "ov004_wifi.h"

/* Opens the bar with the three steps, or moves it on, if the screen before asked for it. */
void Ov004_EnterStep(int step) {
    int entry;

    Ov004_GetScreenEntry(&entry, 0);
    if (entry == UI_STEPS_OPEN) {
        Ov004_OpenStepBar(step);
    } else if (entry == UI_STEPS_CHANGE) {
        Ov004_ChangeStep(step);
    }
}
