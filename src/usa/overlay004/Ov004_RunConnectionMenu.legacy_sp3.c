#include "ov004_wifi.h"

void Ov004_RunConnectionMenu(void) {
    Ov004_ReadConnectionMenuInput();
    Ov004_UpdateConnectionMenu();
    Ov004_HandleConnectionMenuAnswer();
}
