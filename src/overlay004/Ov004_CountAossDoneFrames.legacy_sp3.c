#include "ov004_wifi.h"

extern u8 gOv004_AossDoneFrames;

void Ov004_CountAossDoneFrames(void) {
    gOv004_AossDoneFrames++;
    if (gOv004_AossDoneFrames < 0x78) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutAossDone);
}
