#include "ov004_wifi.h"

void Ov004_RunMoveWarning(void) {
    Ov004_ReadMoveWarningInput();
    Ov004_UpdateMoveWarning();
    Ov004_HandleMoveWarningAnswer();
}
