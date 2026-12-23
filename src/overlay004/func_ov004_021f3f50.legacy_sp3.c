#include "ov004_wifi.h"

extern unsigned char data_ov004_02293be8;
extern unsigned short data_ov004_02293bec;

void func_ov004_021f3f50(void) {
    Network *list;
    int count;
    int i;

    data_ov004_02293bec++;
    if (data_ov004_02293bec < 300) {
        return;
    }
    func_ov004_021f8b84();
    count = func_ov004_021f7cd8(&list);
    if (count == 0) {
        data_ov004_02293be8 = 2;
        func_ov004_021fa898(0xf, 1, 1, -1, 0);
        func_ov004_021f8be8(0x12);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f3d44);
        return;
    }
    for (i = 0; i < count; i++) {
        if (list[i].security != 2) {
            break;
        }
    }
    if (i == count) {
        data_ov004_02293be8 = 3;
        func_ov004_021fa898(0xe, 1, 1, -1, 0);
        func_ov004_021f8be8(0x12);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f3d44);
        return;
    }
    data_ov004_02293be8 = 1;
    func_ov004_021f8be8(0xf);
    func_ov004_021e7958(func_ov004_021f3ebc);
}
