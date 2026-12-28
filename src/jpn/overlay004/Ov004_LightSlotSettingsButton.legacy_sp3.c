#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_LightSlotSettingsButton(void) {
    int slot = gOv004_SlotSettingsButtonPalettes[gOv004_SlotSettingsItem - 0xb];

    Ov004_LoadPalette(gOv004_SlotSettings->palettes[1], slot, slot);
}
