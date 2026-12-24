#include "ov004_wifi.h"

extern u8 data_ov004_0229393c;
extern UiTask *data_ov004_02293944;

void func_ov004_021ec0dc(void) {
    func_ov004_021ec094();
    func_ov004_021ec090();
    func_ov004_021ec060();
    switch (func_ov004_021e7494()) {
    case 0:
        return;
    case 1:
        data_ov004_0229393c = 1;
        func_ov004_02200840(1, data_ov004_02293944);
        data_ov004_02293944 = 0;
        func_ov004_021e7744(func_ov004_021ebdd8);
        break;
    case 2:
        func_ov004_021f8924();
        func_ov004_021fa638(0xc, 1, 1, -1, 0);
        func_ov004_021f8988(9);
        func_ov004_021e340c();
        func_ov004_02200840(1, data_ov004_02293944);
        data_ov004_02293944 = 0;
        func_ov004_021e7744(func_ov004_021ebe5c);
        break;
    }
}
