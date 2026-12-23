#include "ov004_wifi.h"

extern int func_ov004_021def1c(WarpSettings *info);

int func_ov004_021e82ac(void)
{
    WarpSettings info;

    switch (data_ov004_022938f8->step) {
    case 0:
    case 1:
    case 3:
    case 5:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 6:
        if (func_ov004_021def1c(&info) != 1) {
            func_02093b08();
        }
        if (info.security >= 0 && info.security <= 3 && info.keyIndex == 1) {
            return 3;
        }
        return 5;
    case 7:
        return 4;
    }
}
