#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_CountMoveRefusedFrames(void) {
    gOv004_MoveRefusedFrames++;
    if (gOv004_MoveRefusedFrames < 0x78) {
        return;
    }
    Ov004_SetScreen(Ov004_FadeOutMoveRefused);
}
