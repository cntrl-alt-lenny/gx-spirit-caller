#include "ov004_wifi.h"

void Ov004_RunMoveSending(void) {
    Ov004_ReadMoveSendingInput();
    Ov004_UpdateMoveSending();
}
