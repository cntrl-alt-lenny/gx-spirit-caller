#include "ov004_wifi.h"

extern u8 gOv004_SlotSettingsButtonPalettes[];

void Ov004_LightSlotSettingsButton(void) {
    int slot = gOv004_SlotSettingsButtonPalettes[gOv004_SlotSettingsItem - 0xb];

    Ov004_LoadPalette(gOv004_SlotSettings->palettes[1], slot, slot);
}
