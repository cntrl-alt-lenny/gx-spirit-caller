#include "ov004_wifi.h"

extern const u8 gOv004_NoAddress[];
extern void DWCi_BACKUPlConvMaskAddr(int shift, u8 *out);

void Ov004_LoadProfile(int index) {
    WirelessSettings *settings = gOv004_Settings;
    ProfileData *page = &settings->pages[index].data;

    settings->current.data = *page;
    settings->current.slot = index;
    if (memcmp(page->address, gOv004_NoAddress, 4)) {
        gOv004_Settings->current.autoAddress = 0;
    } else {
        gOv004_Settings->current.autoAddress = 1;
    }
    if (memcmp(page->dns1, gOv004_NoAddress, 4) || memcmp(page->dns2, gOv004_NoAddress, 4)) {
        gOv004_Settings->current.autoDns = 0;
    } else {
        gOv004_Settings->current.autoDns = 1;
    }
    DWCi_BACKUPlConvMaskAddr(page->subnetBits, gOv004_Settings->current.subnetMask);
}
