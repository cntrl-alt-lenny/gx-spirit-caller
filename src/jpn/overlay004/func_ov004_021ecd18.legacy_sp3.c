#include "ov004_wifi.h"

void func_ov004_021ecd18(int index, int row) {
    u16 line[17];
    int length;
    int count;
    int i;
    int y;

    length = func_ov004_022004e0(data_ov004_02293954->networks[index].ssid, 0x20);
    y = row * 28;
    if (index >= data_ov004_02293954->visibleCount) {
        return;
    }
    if (length <= 16) {
        y += 6;
    }

    func_02094500(line, 0, sizeof(line));
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        line[i] = data_ov004_02293954->networks[index].ssid[i];
    }
    func_ov004_021fec64(data_ov004_02293954->background, 10, y, 2, 10, line, 1);
    if (length <= 16) {
        return;
    }

    func_02094500(line, 0, sizeof(line));
    count = length - 16;
    for (i = 0; i < count; i++) {
        line[i] = data_ov004_02293954->networks[index].ssid[i + 16];
    }
    func_ov004_021fec64(data_ov004_02293954->background, 10, y + 12, 2, 10, line, 1);
}
