#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_CountWarpDoneFrames(void) {
    gOv004_WarpDoneFrames++;
    if (gOv004_WarpDoneFrames < 0x78) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutWarpDone);
}
