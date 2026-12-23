#include "ov004_wifi.h"

extern u8 data_ov004_022093b4[];

static inline void SetBg0Offset(int x, int y) {
    *(volatile u32 *)0x04000010 = (x & 0x1ff) | ((y << 16) & 0x01ff0000);
}

static inline void SetBg2Offset(int x, int y) {
    *(volatile u32 *)0x04000018 = (x & 0x1ff) | ((y << 16) & 0x01ff0000);
}

void func_ov004_021f06e4(UiTask *task, void *arg) {
    int line;
    int y;

    if (data_ov004_02293974->scrolled == 0) {
        return;
    }
    line = func_0208bcf8(data_ov004_02293970, 29);
    y = func_0208bca0(data_ov004_02293970, 29) - 0x33;
    SetBg0Offset(0, y);
    SetBg2Offset(0, y + data_ov004_022093b4[line]);
    data_ov004_02293974->scrolled = 0;
}
