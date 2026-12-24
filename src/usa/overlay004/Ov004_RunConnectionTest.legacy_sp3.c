#include "ov004_wifi.h"

void Ov004_RunConnectionTest(void) {
    Ov004_ReadConnectionTestInput();
    Ov004_UpdateConnectionTest();
    Ov004_HandleConnectionTestAnswer();
}
