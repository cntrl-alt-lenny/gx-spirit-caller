#include "ov004_wifi.h"
#include <runtime/string.h>

/* Draw one line of the manual connection settings: the network name, the WEP key as asterisks, or
 * one of the addresses. Addresses that are obtained automatically are left blank. */
void Ov004_DrawSlotSettingsLine(int line, int row) {
    WifiProfile *settings = Ov004_GetProfile();

    switch (line) {
    case SLOT_LINE_NAME:
        Ov004_DrawSlotSettingsName(settings->data.ssid, row);
        break;
    case SLOT_LINE_KEY: {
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
    case SLOT_LINE_ADDRESS:
        if (settings->autoAddress) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->data.address, row);
        break;
    case SLOT_LINE_SUBNET_MASK:
        if (settings->autoAddress) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->subnetMask, row);
        break;
    case SLOT_LINE_GATEWAY:
        if (settings->autoAddress) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->data.gateway, row);
        break;
    case SLOT_LINE_DNS1:
        if (settings->autoDns) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->data.dns1, row);
        break;
    case SLOT_LINE_DNS2:
        if (settings->autoDns) {
            return;
        }
        Ov004_DrawSlotSettingsAddress(settings->data.dns2, row);
        break;
    }
}
