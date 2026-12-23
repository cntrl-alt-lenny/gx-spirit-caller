#include "ov004_wifi.h"

void func_ov004_021f1e6c(int index) {
    WifiProfile *profile = func_ov004_021f8b00();
    int value;

    if (profile->autoAddress == index) {
        return;
    }
    if (index != 0) {
        value = data_ov004_02293bd4->autoDns != 0;
    } else {
        data_ov004_02293bd4->autoDns = profile->autoDns;
        value = 0;
    }
    func_ov004_021f8aec(index);
    func_ov004_021f8ad8(value);
    func_ov004_021f1728();
}
