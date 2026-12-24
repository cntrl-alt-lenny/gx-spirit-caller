#include "ov004_wifi.h"

void Ov004_RunMoveFailed(void) {
    Ov004_ReadMoveFailedInput();
    Ov004_UpdateMoveFailed();
    Ov004_HandleMoveFailedAnswer();
}
