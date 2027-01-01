#include "game/download_play.h"
#include "ov004_wifi.h"

void Ov004_StartMb(const MbProgram *a, u16 b) {
    Ov004_SetMbState(DOWNLOAD_OFFERED);
    if (Mb_StartParent(b)) {
        Ov004_SetMbState(DOWNLOAD_FAILED);
        return;
    }
    if (Ov004_RegisterMbGame(a)) {
        return;
    }
    OS_HaltForever();
}
