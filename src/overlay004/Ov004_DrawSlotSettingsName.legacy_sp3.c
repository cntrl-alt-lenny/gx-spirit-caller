#include "ov004_wifi.h"

void Ov004_DrawSlotSettingsName(const u8 *name, int row) {
    u16 line[17];
    int length;
    int count;
    int i;
    int y;

    MI_CpuFill8(line, 0, sizeof(line));
    length = Ov004_GetBoundedLength(name, 0x20);
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        if (name[i] == ' ') {
            line[i] = 0xe01d;
        } else {
            line[i] = name[i];
        }
    }

    y = row * SLOT_ROW_HEIGHT + 2;
    if (length <= 16) {
        y += 5;
    }
    Ov004_DrawSpacedText(gOv004_SlotSettings->canvas, 0x48, y, 2, 8, line, 1);
    if (length <= 16) {
        return;
    }

    MI_CpuFill8(line, 0, sizeof(line));
    count = length - 16;
    for (i = 0; i < count; i++) {
        if (name[i + 16] == ' ') {
            line[i] = 0xe01d;
        } else {
            line[i] = name[i + 16];
        }
    }
    Ov004_DrawSpacedText(gOv004_SlotSettings->canvas, 0x48, y + 12, 2, 8, line, 1);
}
