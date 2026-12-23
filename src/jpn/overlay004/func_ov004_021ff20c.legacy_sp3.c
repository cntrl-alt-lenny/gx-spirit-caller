#include "ov004_wifi.h"

extern char *data_ov004_0220b278[];
extern void NNS_G2dFontInitUTF16(Font *p, void *file);

void func_ov004_021ff20c(void) {
    TextWork *work;
    int i;

    work = func_ov004_021ff740(0x798, 4);
    data_ov004_02293a24 = work;
    data_ov004_02293a24->pool = func_ov004_021fe790(0x20, work->spriteCanvases, 0x38);
    for (i = 0; i < 2; i++) {
        data_ov004_02293a24->fontFiles[i] = func_ov004_021fdb14(data_ov004_0220b278[i], 0, 4);
        NNS_G2dFontInitUTF16(&data_ov004_02293a24->fonts[i], data_ov004_02293a24->fontFiles[i]);
    }
}
