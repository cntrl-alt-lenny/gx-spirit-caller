#include "ov004_wifi.h"

int func_ov004_021f13a4(int item)
{
    WifiProfile *settings = func_ov004_021f8b00();
    int result = 1;

    switch (item) {
    case 7:
        if (settings->autoAddress == 0) {
            result = 0;
        }
        break;
    case 0:
    case 1:
        if ((unsigned char)(settings->data.status + 0xff) <= 1) {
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
