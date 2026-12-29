#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_CountAossDoneFrames(void) {
    gOv004_AossDoneFrames++;
    if (gOv004_AossDoneFrames < 0x78) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutAossDone);
}
