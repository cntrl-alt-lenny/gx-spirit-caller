#include "ov004_wifi.h"

extern const u8 data_ov004_022093a8[];

void func_ov004_021f0530(void) {
    WifiProfile *work;
    int index;

    if ((u8)(data_ov004_02293964 + 0xf5) <= 2) {
        func_ov004_021f05fc();
        return;
    }
    work = func_ov004_021f88a0();
    index = data_ov004_0229396c + func_0208bcf8(data_ov004_02293970, 29);
    switch (index) {
    case 2:
        if (work->autoAddress) {
            data_ov004_02293964 = 2;
        } else {
            data_ov004_02293964 = 3;
        }
        break;
    case 6:
        if (work->autoDns) {
            data_ov004_02293964 = 7;
        } else {
            data_ov004_02293964 = 8;
        }
        break;
    default:
        data_ov004_02293964 = data_ov004_022093a8[index];
        break;
    }
    func_ov004_021f05fc();
}
