#include "ov004_wifi.h"

void Ov004_RunTestFailed(void) {
    Ov004_ReadTestFailedInput();
    Ov004_UpdateTestFailed();
    Ov004_HandleTestFailedAnswer();
}
