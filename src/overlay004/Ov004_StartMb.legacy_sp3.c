#include "ov004_wifi.h"

extern int func_020a3afc(int channel);

void Ov004_StartMb(const DownloadProgram *a, u16 b) {
    Ov004_SetMbState(2);
    if (func_020a3afc(b)) {
        Ov004_SetMbState(7);
        return;
    }
    if (Ov004_RegisterMbGame(a)) {
        return;
    }
    func_02093bfc();
}
