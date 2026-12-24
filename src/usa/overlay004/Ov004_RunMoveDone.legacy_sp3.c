#include "ov004_wifi.h"

void Ov004_RunMoveDone(void) {
    Ov004_ReadMoveDoneInput();
    Ov004_UpdateMoveDone();
    Ov004_HandleMoveDoneAnswer();
}
