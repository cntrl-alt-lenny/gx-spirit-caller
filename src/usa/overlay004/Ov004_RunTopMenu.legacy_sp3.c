#include "ov004_wifi.h"

void Ov004_RunTopMenu(void) {
    Ov004_ReadTopMenuInput();
    Ov004_UpdateTopMenu();
    Ov004_HandleTopMenuAnswer();
}
