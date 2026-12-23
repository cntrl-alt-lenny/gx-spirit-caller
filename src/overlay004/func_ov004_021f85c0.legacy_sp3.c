#include "ov004_wifi.h"

extern u8 data_ov004_022098d8[];
extern void DWCi_BACKUPlConvMaskAddr(int shift, unsigned char *out);

void func_ov004_021f85c0(int index) {
    WirelessSettings *settings = data_ov004_02293c30;
    ProfileData *page = &settings->pages[index].data;

    settings->current.data = *page;
    settings->current.slot = index;
    if (memcmp(page->address, data_ov004_022098d8, 4)) {
        data_ov004_02293c30->current.autoAddress = 0;
    } else {
        data_ov004_02293c30->current.autoAddress = 1;
    }
    if (memcmp(page->dns1, data_ov004_022098d8, 4) ||
        memcmp(page->dns2, data_ov004_022098d8, 4)) {
        data_ov004_02293c30->current.autoDns = 0;
    } else {
        data_ov004_02293c30->current.autoDns = 1;
    }
    DWCi_BACKUPlConvMaskAddr(page->subnetBits, data_ov004_02293c30->current.subnetMask);
}
