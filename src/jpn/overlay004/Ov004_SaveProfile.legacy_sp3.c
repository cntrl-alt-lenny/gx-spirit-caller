#include "ov004_wifi.h"

extern int DWCi_BACKUPlConvMaskCidr(u8 *p);

void Ov004_SaveProfile(void) {
    WifiProfile *edit = &gOv004_Settings->current;
    ProfileData *page = &gOv004_Settings->pages[edit->slot].data;

    *page = edit->data;
    if (edit->autoAddress) {
        MI_CpuFill8(page->address, 0, 4);
        MI_CpuFill8(page->gateway, 0, 4);
        page->subnetBits = 0;
    } else {
        MI_CpuCopyBytes(edit->data.address, page->address, 4);
        MI_CpuCopyBytes(edit->data.gateway, page->gateway, 4);
        page->subnetBits = DWCi_BACKUPlConvMaskCidr(edit->subnetMask);
    }
    if (edit->autoDns) {
        MI_CpuFill8(page->dns1, 0, sizeof(page->dns1) + sizeof(page->dns2));
    } else {
        MI_CpuCopyBytes(edit->data.dns1, page->dns1, sizeof(page->dns1) + sizeof(page->dns2));
    }
    Ov004_WriteSettingsPage(edit->slot);
}
