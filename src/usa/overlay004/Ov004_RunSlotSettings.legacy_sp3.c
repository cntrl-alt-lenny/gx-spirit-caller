#include "ov004_wifi.h"

void Ov004_RunSlotSettings(void) {
    Ov004_ReadSlotSettingsInput();
    Ov004_HandleSlotSettingsScrollBar();
}
