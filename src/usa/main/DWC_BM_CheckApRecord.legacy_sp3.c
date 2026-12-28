/* DWC_BM_CheckApRecord: 1 if a page of the Wi-Fi settings is empty or its saved values pass simple checks:
 * the network name, and where they are set by hand the address, the gateway and one of the two name
 * servers. Whether the connection works is not tried. */
#include "../game/dwc_session.h"
#include <runtime/string.h>

enum { LAST_STATUS = 2, ADDRESS_BITS = 32 };

extern const char gDwcBmZeroAddress[];      /* the address 0.0.0.0 */

extern int DWC_BACKUPlCheckSsid(const unsigned char *ssid);
extern int DWC_BACKUPlCheckAddress(const unsigned char *address);
extern void DWCi_BACKUPlConvMaskAddr(int bits, unsigned char *mask);
extern int DWC_BACKUPlCheckIp(const void *address, const void *mask);

int DWC_BM_CheckApRecord(DwcSettingsPage *page) {
    unsigned char mask[8];
    unsigned char value;

    value = page->status;
    if (value == DWC_PAGE_EMPTY) {
        return 1;
    }
    if (value > LAST_STATUS) {
        return 0;
    }
    if (DWC_BACKUPlCheckSsid(page->ssid) == 0) {
        return 0;
    }
    if (memcmp(page->address, gDwcBmZeroAddress, sizeof(page->address)) != 0) {
        if (DWC_BACKUPlCheckAddress(page->gateway) == 0) {
            return 0;
        }
        value = page->subnetBits;
        if (value > ADDRESS_BITS) {
            return 0;
        }
        DWCi_BACKUPlConvMaskAddr(value, mask);
        if (DWC_BACKUPlCheckIp(page->address, mask) == 0) {
            return 0;
        }
    }
    if (memcmp(page->dns1, gDwcBmZeroAddress, sizeof(page->dns1)) != 0) {
        if (DWC_BACKUPlCheckAddress(page->dns1) == 0) {
            if (DWC_BACKUPlCheckAddress(page->dns2) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
