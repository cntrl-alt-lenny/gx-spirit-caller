#include "ov004_wifi.h"

void func_ov004_021f2478(void) {
    int value;

    func_ov004_021f8b00();
    func_ov004_021e78e0(0, &value);
    if (value != 0) {
        return;
    }
    data_ov004_02293bd0 = 0;
    data_ov004_02293bc4 = 0;
    data_ov004_02293bcc = 0;
}
