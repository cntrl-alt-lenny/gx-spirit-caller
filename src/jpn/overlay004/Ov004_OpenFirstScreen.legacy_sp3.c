#include "ov004_wifi.h"

void Ov004_OpenFirstScreen(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    switch (Ov004_GetStartMode()) {
    case START_MENU:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenTopMenu);
        break;
    case START_CONNECTIONS:
        Ov004_SetScreenEntry(UI_STEPS_OPEN, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenConnectionMenu);
        break;
    }
}
