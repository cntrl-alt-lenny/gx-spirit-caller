#include "ov004_wifi.h"

extern unsigned char data_ov004_02293be4;

void func_ov004_021f3828(void) {
    switch (func_ov004_021e84c0()) {
    case 1:
        data_ov004_02293be4 = 1;
        func_ov004_021e7958(func_ov004_021f3a1c);
        break;
    case 4:
        data_ov004_02293be4 = 0;
        func_ov004_021f8b84();
        func_ov004_021f8be8(9);
        func_ov004_021fa898(0xd, 1, 1, -1, 0);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f37f0);
        break;
    }
}
