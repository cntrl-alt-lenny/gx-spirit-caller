#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_LightSlotSettingsChoice(void) {
    UiChoiceItems keys = gOv004_SlotSettingsChoiceItems;
    int i;

    for (i = 0; i < 4; i++) {
        if (gOv004_SlotSettingsItem == keys.key[i]) {
            gOv004_SlotSettings->litTimers[i] = 0x14;
            if (i & 1) {
                gOv004_SlotSettings->litTimers[i - 1] = 0;
                return;
            } else {
                gOv004_SlotSettings->litTimers[i + 1] = 0;
                return;
            }
        }
    }
}
