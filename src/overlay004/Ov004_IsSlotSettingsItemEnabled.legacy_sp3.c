#include "ov004_wifi.h"

/* Fields that are filled in automatically cannot be chosen, nor the name and key of a network that
 * AOSS or WARP has set up. An automatic DNS needs an automatic address. */
int Ov004_IsSlotSettingsItemEnabled(int item) {
    WifiProfile *settings = Ov004_GetProfile();
    int result = 1;

    switch (item) {
    case SLOT_ITEM_AUTO_DNS:
        if (settings->autoAddress == 0) {
            result = 0;
        }
        break;
    case SLOT_ITEM_NAME:
    case SLOT_ITEM_KEY:
        if (settings->data.status == 1 || settings->data.status == 2) {    /* AOSS, WARP */
            result = 0;
        }
        break;
    case SLOT_ITEM_ADDRESS:
    case SLOT_ITEM_SUBNET_MASK:
    case SLOT_ITEM_GATEWAY:
        if (settings->autoAddress != 0) {
            result = 0;
        }
        break;
    case SLOT_ITEM_DNS1:
    case SLOT_ITEM_LAST:
        if (settings->autoDns != 0) {
            result = 0;
        }
        break;
    }
    return result;
}
