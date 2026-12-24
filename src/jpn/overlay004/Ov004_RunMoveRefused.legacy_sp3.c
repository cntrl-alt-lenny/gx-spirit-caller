#include "ov004_wifi.h"

void Ov004_RunMoveRefused(void) {
    Ov004_CountMoveRefusedFrames();
    Ov004_UpdateMoveRefused();
}
