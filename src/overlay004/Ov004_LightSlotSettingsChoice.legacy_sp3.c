#include "ov004_wifi.h"

typedef struct {
    u8 key[4];
} TimerKeys;

extern TimerKeys gOv004_SlotSettingsChoiceItems;

void Ov004_LightSlotSettingsChoice(void) {
    TimerKeys keys = gOv004_SlotSettingsChoiceItems;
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
