/* func_ov004_021f158c: draw one line of the manual connection settings: the
 * network name, the WEP key as asterisks, or one of the addresses. Addresses
 * that are obtained automatically are left blank. */

#include "ov004_wifi.h"

extern int func_020a73d4(int dst, int value, int size);

void func_ov004_021f158c(int item, int row) {
    WifiProfile *settings = func_ov004_021f8b00();

    switch (item) {
    case 0:
        func_ov004_021f1124(settings->data.ssid, row);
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
        func_020945f4(stars, 0, sizeof(stars));
        func_020a73d4((int)stars, '*', length);
        func_ov004_021f1124(stars, row);
        break;
    }
    case 3:
        if (settings->autoAddress) {
            return;
        }
        func_ov004_021f109c(settings->data.address, row);
        break;
    case 4:
        if (settings->autoAddress) {
            return;
        }
        func_ov004_021f109c(settings->subnetMask, row);
        break;
    case 5:
        if (settings->autoAddress) {
            return;
        }
        func_ov004_021f109c(settings->data.gateway, row);
        break;
    case 7:
        if (settings->autoDns) {
            return;
        }
        func_ov004_021f109c(settings->data.dns1, row);
        break;
    case 8:
        if (settings->autoDns) {
            return;
        }
        func_ov004_021f109c(settings->data.dns2, row);
        break;
    }
}
