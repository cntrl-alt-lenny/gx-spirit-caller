#include "ov004_wifi.h"

void func_ov004_021fe5c8(int file, int index, UiOam *dst) {
    UiCell *entries = data_ov004_02293a18[file];
    int count = entries[index].count;
    char *src = (char *)entries + entries[index].offset;
    u16 color[4];
    int i;

    Fill32(0, color, sizeof(color));
    for (i = 0; i < count; i++) {
        func_020943b0(src, color, 6);
        Copy32(color, dst, sizeof(color));
        src += 6;
        dst++;
    }
}
