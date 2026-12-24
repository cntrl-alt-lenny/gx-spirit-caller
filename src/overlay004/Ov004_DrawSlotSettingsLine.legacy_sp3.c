#include "ov004_wifi.h"
#include <runtime/string.h>

/* Draw one line of the manual connection settings: the network name, the WEP key as asterisks, or
 * one of the addresses. Addresses that are obtained automatically are left blank. */
void Ov004_DrawSlotSettingsLine(int item, int row) {
    WifiProfile *settings = Ov004_GetProfile();

    switch (item) {
    case 0:
        Ov004_DrawSlotSettingsName(settings->data.ssid, row);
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
        MI_CpuFill8(stars, 0, sizeof(stars));
        memset(stars, '*', length);
        Ov004_DrawSlotSettingsName(stars, row);
        break;
    }
    case 3:
        if (settings->autoAddress) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->data.address, row);
        break;
    case 4:
        if (settings->autoAddress) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->subnetMask, row);
        break;
    case 5:
        if (settings->autoAddress) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->data.gateway, row);
        break;
    case 7:
        if (settings->autoDns) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->data.dns1, row);
        break;
    case 8:
        if (settings->autoDns) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->data.dns2, row);
        break;
    }
}
