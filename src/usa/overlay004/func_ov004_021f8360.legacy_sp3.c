#include "ov004_wifi.h"

extern u8 data_ov004_02209678[];
extern void func_020442a8(int shift, unsigned char *out);

void func_ov004_021f8360(int index) {
    WirelessSettings *settings = data_ov004_022939d0;
    ProfileData *page = &settings->pages[index].data;

    settings->current.data = *page;
    settings->current.slot = index;
    if (func_020a734c(page->address, data_ov004_02209678, 4)) {
        data_ov004_022939d0->current.autoAddress = 0;
    } else {
        data_ov004_022939d0->current.autoAddress = 1;
    }
    if (func_020a734c(page->dns1, data_ov004_02209678, 4) ||
        func_020a734c(page->dns2, data_ov004_02209678, 4)) {
        data_ov004_022939d0->current.autoDns = 0;
    } else {
        data_ov004_022939d0->current.autoDns = 1;
    }
    func_020442a8(page->subnetBits, data_ov004_022939d0->current.subnetMask);
}
