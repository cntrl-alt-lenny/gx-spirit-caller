#include "ov004_wifi.h"

void func_ov004_021fe828(int file, int index, UiOam *dst) {
    UiCell *entries = data_ov004_02293c78[file];
    int count = entries[index].count;
    char *src = (char *)entries + entries[index].offset;
    u16 color[4];
    int i;

    Fill32(0, color, sizeof(color));
    for (i = 0; i < count; i++) {
        func_020944a4(src, color, 6);
        Copy32(color, dst, sizeof(color));
        src += 6;
        dst++;
    }
}
