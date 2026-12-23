#include "ov004_wifi.h"

extern void func_ov004_021feec4(void *, int, int, int, int, const u16 *, int);

void func_ov004_021ecf78(int index, int row) {
    u16 line[17];
    int length;
    int count;
    int i;
    int y;

    length = func_ov004_02200740(data_ov004_02293bb4->networks[index].name, 0x20);
    y = row * 28;
    if (index >= data_ov004_02293bb4->visibleCount) {
        return;
    }
    if (length <= 16) {
        y += 6;
    }

    func_020945f4(line, 0, sizeof(line));
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        line[i] = data_ov004_02293bb4->networks[index].name[i];
    }
    func_ov004_021feec4(data_ov004_02293bb4->background, 10, y, 2, 10, line, 1);
    if (length <= 16) {
        return;
    }

    func_020945f4(line, 0, sizeof(line));
    count = length - 16;
    for (i = 0; i < count; i++) {
        line[i] = data_ov004_02293bb4->networks[index].name[i + 16];
    }
    func_ov004_021feec4(data_ov004_02293bb4->background, 10, y + 12, 2, 10, line, 1);
}
