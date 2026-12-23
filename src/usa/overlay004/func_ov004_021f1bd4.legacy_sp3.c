#include "ov004_wifi.h"

void func_ov004_021f1bd4(int value) {
        int current = func_ov004_021f88a0()->autoDns;

    if (current == value) {
        return;
    }
    data_ov004_02293974->autoDns = value;
    func_ov004_021f8878(value);
    func_ov004_021f14c8();
}
