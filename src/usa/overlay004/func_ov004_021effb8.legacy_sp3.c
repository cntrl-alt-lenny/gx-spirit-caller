#include "ov004_wifi.h"

extern int DWC_BACKUPlCheckAddress(const unsigned char *p);
extern int DWC_BACKUPlCheckIp(const void *a, const void *b);

int func_ov004_021effb8(void)
{
    WifiProfile *settings = func_ov004_021f88a0();

    if (settings->data.ssid[0] == 0) {
        return 0;
    }
    if (settings->autoDns == 0 && DWC_BACKUPlCheckAddress(settings->data.dns1) == 0 &&
        DWC_BACKUPlCheckAddress(settings->data.dns2) == 0) {
        return 0;
    }
    if (settings->autoAddress == 0) {
        if (DWC_BACKUPlCheckAddress(settings->data.address) == 0) {
            return 0;
        }
        if (DWC_BACKUPlCheckAddress(settings->data.gateway) == 0) {
            return 0;
        }
        if (DWC_BACKUPlCheckIp(settings->data.address, settings->subnetMask) == 0) {
            return 0;
        }
    }
    return 1;
}
