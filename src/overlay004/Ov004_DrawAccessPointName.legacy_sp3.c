#include "ov004_wifi.h"

void Ov004_DrawAccessPointName(int index, int row) {
    u16 line[17];
    int length;
    int count;
    int i;
    int y;

    length = Ov004_GetBoundedLength(gOv004_AccessPoints->networks[index].ssid, 0x20);
    y = row * NETWORK_ROW_HEIGHT;
    if (index >= gOv004_AccessPoints->visibleCount) {
        return;
    }
    if (length <= 16) {
        y += 6;
    }

    MI_CpuFill8(line, 0, sizeof(line));
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        line[i] = gOv004_AccessPoints->networks[index].ssid[i];
    }
    Ov004_DrawSpacedText(gOv004_AccessPoints->canvas, 10, y, 2, 10, line, 1);
    if (length <= 16) {
        return;
    }

    MI_CpuFill8(line, 0, sizeof(line));
    count = length - 16;
    for (i = 0; i < count; i++) {
        line[i] = gOv004_AccessPoints->networks[index].ssid[i + 16];
    }
    Ov004_DrawSpacedText(gOv004_AccessPoints->canvas, 10, y + 12, 2, 10, line, 1);
}
