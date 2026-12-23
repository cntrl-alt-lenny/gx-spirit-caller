#include "ov004_wifi.h"

extern u8 data_ov004_02209614[];

static inline void SetBg0Offset(int x, int y) {
    *(volatile u32 *)0x04000010 = (x & 0x1ff) | ((y << 16) & 0x01ff0000);
}

static inline void SetBg2Offset(int x, int y) {
    *(volatile u32 *)0x04000018 = (x & 0x1ff) | ((y << 16) & 0x01ff0000);
}

void func_ov004_021f0944(UiTask *task, void *arg) {
    int line;
    int y;

    if (data_ov004_02293bd4->scrolled == 0) {
        return;
    }
    line = func_0208bde0(data_ov004_02293bd0, 29);
    y = func_0208bd88(data_ov004_02293bd0, 29) - 0x33;
    SetBg0Offset(0, y);
    SetBg2Offset(0, y + data_ov004_02209614[line]);
    data_ov004_02293bd4->scrolled = 0;
}
