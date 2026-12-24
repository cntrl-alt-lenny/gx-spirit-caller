#include "ov004_wifi.h"

void Ov004_UpdateSlotSettingsLights(UiTask *task, void *arg) {
    int i;

    for (i = 0; i < 4; i++) {
        if (gOv004_SlotSettings->litTimers[i] != 0) {
            gOv004_SlotSettings->litTimers[i]--;
            if (gOv004_SlotSettings->litTimers[i] == 0) {
                Ov004_DrawSlotSettings();
            }
        }
    }
}
