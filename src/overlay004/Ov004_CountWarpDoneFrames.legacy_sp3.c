#include "ov004_wifi.h"

extern u8 gOv004_WarpDoneFrames;

void Ov004_CountWarpDoneFrames(void) {
    gOv004_WarpDoneFrames++;
    if (gOv004_WarpDoneFrames < 0x78) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutWarpDone);
}
