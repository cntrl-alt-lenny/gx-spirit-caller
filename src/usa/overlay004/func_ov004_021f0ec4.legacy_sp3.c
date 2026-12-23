#include "ov004_wifi.h"

void func_ov004_021f0ec4(const u8 *name, int row) {
    u16 line[17];
    int length;
    int count;
    int i;
    int y;

    func_02094500(line, 0, sizeof(line));
    length = func_ov004_022004e0(name, 0x20);
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        if (name[i] == ' ') {
            line[i] = 0xe01d;
        } else {
            line[i] = name[i];
        }
    }

    y = row * 29 + 2;
    if (length <= 16) {
        y += 5;
    }
    func_ov004_021fec64(data_ov004_02293974->canvas, 0x48, y, 2, 8, line, 1);
    if (length <= 16) {
        return;
    }

    func_02094500(line, 0, sizeof(line));
    count = length - 16;
    for (i = 0; i < count; i++) {
        if (name[i + 16] == ' ') {
            line[i] = 0xe01d;
        } else {
            line[i] = name[i + 16];
        }
    }
    func_ov004_021fec64(data_ov004_02293974->canvas, 0x48, y + 12, 2, 8, line, 1);
}
