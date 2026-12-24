#include "ov004_wifi.h"

void Ov004_CancelMb(void) {
    Ov004_SetMbState(6);
    func_020a39ec();
}
