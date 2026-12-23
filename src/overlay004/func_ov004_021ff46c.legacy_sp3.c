#include "ov004_wifi.h"

extern char *data_ov004_0220b4d8[];
extern void NNS_G2dFontInitUTF16(Font *p, void *file);

void func_ov004_021ff46c(void) {
    TextWork *work;
    int i;

    work = func_ov004_021ff9a0(0x798, 4);
    data_ov004_02293c84 = work;
    data_ov004_02293c84->pool = func_ov004_021fe9f0(0x20, work->spriteCanvases, 0x38);
    for (i = 0; i < 2; i++) {
        data_ov004_02293c84->fontFiles[i] = func_ov004_021fdd74(data_ov004_0220b4d8[i], 0, 4);
        NNS_G2dFontInitUTF16(&data_ov004_02293c84->fonts[i], data_ov004_02293c84->fontFiles[i]);
    }
}
