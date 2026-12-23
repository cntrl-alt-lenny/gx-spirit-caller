#include "ov004_wifi.h"

extern u8 data_ov004_022098d8[];
extern void func_020442f8(int shift, unsigned char *out);

void func_ov004_021f85c0(int index) {
    WirelessSettings *settings = data_ov004_02293c30;
    ProfileData *page = &settings->pages[index].data;

    settings->current.data = *page;
    settings->current.slot = index;
    if (func_020a7440(page->address, data_ov004_022098d8, 4)) {
        data_ov004_02293c30->current.autoAddress = 0;
    } else {
        data_ov004_02293c30->current.autoAddress = 1;
    }
    if (func_020a7440(page->dns1, data_ov004_022098d8, 4) ||
        func_020a7440(page->dns2, data_ov004_022098d8, 4)) {
        data_ov004_02293c30->current.autoDns = 0;
    } else {
        data_ov004_02293c30->current.autoDns = 1;
    }
    func_020442f8(page->subnetBits, data_ov004_02293c30->current.subnetMask);
}
