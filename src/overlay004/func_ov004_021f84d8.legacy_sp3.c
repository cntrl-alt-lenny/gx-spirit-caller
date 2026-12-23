#include "ov004_wifi.h"

extern int DWCi_BACKUPlConvMaskCidr(unsigned char *p);

void func_ov004_021f84d8(void) {
    WifiProfile *edit = &data_ov004_02293c30->current;
    ProfileData *page = &data_ov004_02293c30->pages[edit->slot].data;

    *page = edit->data;
    if (edit->autoAddress) {
        MI_CpuFill8(page->address, 0, 4);
        MI_CpuFill8(page->gateway, 0, 4);
        page->subnetBits = 0;
    } else {
        func_02094688(edit->data.address, page->address, 4);
        func_02094688(edit->data.gateway, page->gateway, 4);
        page->subnetBits = DWCi_BACKUPlConvMaskCidr(edit->subnetMask);
    }
    if (edit->autoDns) {
        MI_CpuFill8(page->dns1, 0, sizeof(page->dns1) + sizeof(page->dns2));
    } else {
        func_02094688(edit->data.dns1, page->dns1, sizeof(page->dns1) + sizeof(page->dns2));
    }
    func_ov004_021f8034(edit->slot);
}
