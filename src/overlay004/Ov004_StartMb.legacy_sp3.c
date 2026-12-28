#include "ov004_wifi.h"

extern int Mb_StartParent(int channel);

void Ov004_StartMb(const DownloadProgram *a, u16 b) {
    Ov004_SetMbState(2);
    if (Mb_StartParent(b)) {
        Ov004_SetMbState(7);
        return;
    }
    if (Ov004_RegisterMbGame(a)) {
        return;
    }
    OS_HaltForever();
}
