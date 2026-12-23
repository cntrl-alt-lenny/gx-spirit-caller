#include "ov004_wifi.h"

extern const u8 data_ov004_02209608[];

void func_ov004_021f0790(void) {
    WifiProfile *work;
    int index;

    if ((u8)(data_ov004_02293bc4 + 0xf5) <= 2) {
        func_ov004_021f085c();
        return;
    }
    work = func_ov004_021f8b00();
    index = data_ov004_02293bcc + func_0208bde0(data_ov004_02293bd0, 29);
    switch (index) {
    case 2:
        if (work->autoAddress) {
            data_ov004_02293bc4 = 2;
        } else {
            data_ov004_02293bc4 = 3;
        }
        break;
    case 6:
        if (work->autoDns) {
            data_ov004_02293bc4 = 7;
        } else {
            data_ov004_02293bc4 = 8;
        }
        break;
    default:
        data_ov004_02293bc4 = data_ov004_02209608[index];
        break;
    }
    func_ov004_021f085c();
}
