#include "ov004_wifi.h"

extern unsigned char data_ov004_02293938;

void func_ov004_021eb8fc(int which) {
    func_ov004_021f8924();
    if (which == 0) {
        data_ov004_02293938 = 1;
        func_ov004_021f8988(0x10);
    } else {
        data_ov004_02293938 = 2;
        func_ov004_021f8988(0x12);
    }
    func_ov004_021e80cc(0);
    func_ov004_021e7744(func_ov004_021ebb0c);
}
