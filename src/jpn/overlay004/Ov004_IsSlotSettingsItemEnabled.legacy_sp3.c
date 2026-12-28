#include "ov004_wifi.h"

/* Items: 0 and 1 the network's name and key; 2 and 3 address automatic yes or no, 4 to 6 the
 * address fields; 7 and 8 DNS automatic yes or no, 9 and 10 the DNS fields. */
int Ov004_IsSlotSettingsItemEnabled(int item) {
    WifiProfile *settings = Ov004_GetProfile();
    int result = 1;

    switch (item) {
    case 7:
        if (settings->autoAddress == 0) {
            result = 0;
        }
        break;
    case 0:
    case 1:
        if (settings->data.status == 1 || settings->data.status == 2) {    /* AOSS, WARP */
            result = 0;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (settings->autoAddress != 0) {
            result = 0;
        }
        break;
    case 9:
    case 10:
        if (settings->autoDns != 0) {
            result = 0;
        }
        break;
    }
    return result;
}
