#include "ov004_wifi.h"

extern unsigned char data_ov004_02293984;

void func_ov004_021f35c8(void) {
    switch (func_ov004_021e82ac()) {
    case 1:
        data_ov004_02293984 = 1;
        func_ov004_021e7744(func_ov004_021f37bc);
        break;
    case 4:
        data_ov004_02293984 = 0;
        func_ov004_021f8924();
        func_ov004_021f8988(9);
        func_ov004_021fa638(0xd, 1, 1, -1, 0);
        func_ov004_021e340c();
        func_ov004_021e7744(func_ov004_021f3590);
        break;
    }
}
