#include "ov004_wifi.h"

void Ov004_RunSlotMenu(void) {
    Ov004_ReadSlotMenuInput();
    Ov004_UpdateSlotMenu();
    Ov004_HandleSlotMenuAnswer();
}
