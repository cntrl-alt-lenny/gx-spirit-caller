#include "ov004_wifi.h"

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
        if ((u8)(settings->data.status + 0xff) <= 1) {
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
