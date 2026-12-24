#include "ov004_wifi.h"

void Ov004_RunEraseDone(void) {
    Ov004_ReadEraseDoneInput();
    Ov004_UpdateEraseDone();
    Ov004_HandleEraseDoneAnswer();
}
