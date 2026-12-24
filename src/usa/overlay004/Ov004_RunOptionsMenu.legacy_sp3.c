#include "ov004_wifi.h"

void Ov004_RunOptionsMenu(void) {
    Ov004_ReadOptionsMenuInput();
    Ov004_UpdateOptionsMenu();
    Ov004_HandleOptionsMenuAnswer();
}
