/* func_ov004_021f132c: draw one line of the manual connection settings: the
 * network name, the WEP key as asterisks, or one of the addresses. Addresses
 * that are obtained automatically are left blank. */

#include "ov004_wifi.h"

extern void *func_020a72e0(void *dst, int value, int size);

void func_ov004_021f132c(int item, int row) {
    WifiProfile *settings = func_ov004_021f88a0();

    switch (item) {
    case 0:
        func_ov004_021f0ec4(settings->data.ssid, row);
        break;
    case 1: {
        u8 stars[0x21];
        int length;

        switch (settings->data.wepMode) {
        case 0:
            return;
        case 1:
            length = 10;
            break;
        case 2:
            length = 26;
            break;
        case 3:
            length = 32;
            break;
        }
        if (settings->data.wepFormat == 1) {
            length /= 2;
        }
        func_02094500(stars, 0, sizeof(stars));
        func_020a72e0(stars, '*', length);
        func_ov004_021f0ec4(stars, row);
        break;
    }
    case 3:
        if (settings->autoAddress) {
            return;
        }
        func_ov004_021f0e3c(settings->data.address, row);
        break;
    case 4:
        if (settings->autoAddress) {
            return;
        }
        func_ov004_021f0e3c(settings->subnetMask, row);
        break;
    case 5:
        if (settings->autoAddress) {
            return;
        }
        func_ov004_021f0e3c(settings->data.gateway, row);
        break;
    case 7:
        if (settings->autoDns) {
            return;
        }
        func_ov004_021f0e3c(settings->data.dns1, row);
        break;
    case 8:
        if (settings->autoDns) {
            return;
        }
        func_ov004_021f0e3c(settings->data.dns2, row);
        break;
    }
}
