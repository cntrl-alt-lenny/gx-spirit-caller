#include "ov004_wifi.h"

extern const u16 gOv004_SlotSettingsAddressFormat[];

void Ov004_DrawSlotSettingsAddress(u8 *addr, int row) {
    u16 text[0x10];

    swprintf(text, 0x10, gOv004_SlotSettingsAddressFormat, addr[0], addr[1], addr[2], addr[3]);
    Ov004_DrawSpacedText(gOv004_SlotSettings->canvas, 0x5f, row * 0x1d + 8, 2, 7, text, 1);
}
