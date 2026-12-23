#include "ov004_wifi.h"

void func_ov004_021f1e34(int value) {
        int current = func_ov004_021f8b00()->autoDns;

    if (current == value) {
        return;
    }
    data_ov004_02293bd4->autoDns = value;
    func_ov004_021f8ad8(value);
    func_ov004_021f1728();
}
