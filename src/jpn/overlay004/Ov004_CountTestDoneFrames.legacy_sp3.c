#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_CountTestDoneFrames(void) {
    int value;

    gOv004_TestDoneFrames++;
    if (gOv004_TestDoneFrames < 0xb4) {
        return;
    }
    Ov004_GetScreenArgs(0, &value);
    switch (Ov004_GetStartMode()) {
    case 0:
        break;
    case 1:
        if (value != 0) {
            Ov004_SetScreen(Ov004_FadeOutProgram);
            return;
        }
        break;
    }
    Ov004_SetScreen(Ov004_FadeOutTestDone);
}
