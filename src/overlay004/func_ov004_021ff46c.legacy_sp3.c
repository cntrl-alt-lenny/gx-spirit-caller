#include "ov004_wifi.h"

extern char *data_ov004_0220b4d8[];
extern void func_0208016c(Font *p, int arg1);

void func_ov004_021ff46c(void) {
    TextWork *work;
    int i;

    work = func_ov004_021ff9a0(0x798, 4);
    data_ov004_02293c84 = work;
    data_ov004_02293c84->pool = func_ov004_021fe9f0(0x20, work->spriteCanvases, 0x38);
    for (i = 0; i < 2; i++) {
        data_ov004_02293c84->fontFiles[i] = func_ov004_021fdd74(data_ov004_0220b4d8[i], 0, 4);
        func_0208016c(&data_ov004_02293c84->fonts[i], (int)data_ov004_02293c84->fontFiles[i]);
    }
}
