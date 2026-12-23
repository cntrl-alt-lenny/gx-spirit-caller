#include "ov004_wifi.h"

extern int func_020441d8(const unsigned char *p);
extern int func_02044204(const void *a, const void *b);

int func_ov004_021effb8(void)
{
    WifiProfile *settings = func_ov004_021f88a0();

    if (settings->data.ssid[0] == 0) {
        return 0;
    }
    if (settings->autoDns == 0 && func_020441d8(settings->data.dns1) == 0 &&
        func_020441d8(settings->data.dns2) == 0) {
        return 0;
    }
    if (settings->autoAddress == 0) {
        if (func_020441d8(settings->data.address) == 0) {
            return 0;
        }
        if (func_020441d8(settings->data.gateway) == 0) {
            return 0;
        }
        if (func_02044204(settings->data.address, settings->subnetMask) == 0) {
            return 0;
        }
    }
    return 1;
}
