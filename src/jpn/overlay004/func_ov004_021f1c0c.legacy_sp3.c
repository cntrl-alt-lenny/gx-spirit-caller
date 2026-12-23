#include "ov004_wifi.h"

void func_ov004_021f1c0c(int index) {
    WifiProfile *profile = func_ov004_021f88a0();
    int value;

    if (profile->autoAddress == index) {
        return;
    }
    if (index != 0) {
        value = data_ov004_02293974->autoDns != 0;
    } else {
        data_ov004_02293974->autoDns = profile->autoDns;
        value = 0;
    }
    func_ov004_021f888c(index);
    func_ov004_021f8878(value);
    func_ov004_021f14c8();
}
