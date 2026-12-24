#include "ov004_wifi.h"

void Ov004_RunMoveWait(void) {
    Ov004_ReadMoveWaitInput();
    Ov004_UpdateMoveWait();
    Ov004_HandleMoveWaitAnswer();
}
