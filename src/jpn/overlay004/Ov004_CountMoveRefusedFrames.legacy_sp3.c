#include "ov004_wifi.h"

extern u8 gOv004_MoveRefusedFrames;

void Ov004_CountMoveRefusedFrames(void) {
    gOv004_MoveRefusedFrames++;
    if (gOv004_MoveRefusedFrames < 0x78) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutMoveRefused);
}
