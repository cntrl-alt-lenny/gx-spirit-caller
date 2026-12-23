#include "ov004_wifi.h"

extern unsigned char data_ov004_0229397c;

void func_ov004_021f2e4c(void)
{
    switch (func_ov004_021e82ac()) {
    case 3:
        data_ov004_0229397c = 1;
        func_ov004_021f8924();
        func_ov004_021e8280();
        func_ov004_021e7744(func_ov004_021f307c);
        break;
    case 4:
        data_ov004_0229397c = 0;
        func_ov004_021f8924();
        func_ov004_021f8988(9);
        func_ov004_021fa638(0xd, 1, 1, -1, 0);
        func_ov004_021e340c();
        func_ov004_021e7744(func_ov004_021f2e14);
        break;
    case 5:
        data_ov004_0229397c = 0;
        func_ov004_021f8924();
        func_ov004_021f8988(0x12);
        func_ov004_021fa638(0xe, 1, 1, -1, 0);
        func_ov004_021e340c();
        func_ov004_021e7744(func_ov004_021f2e14);
        break;
    }
}
