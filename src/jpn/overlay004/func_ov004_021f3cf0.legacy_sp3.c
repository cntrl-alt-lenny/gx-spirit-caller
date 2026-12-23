#include "ov004_wifi.h"

extern unsigned char data_ov004_02293988;
extern unsigned short data_ov004_0229398c;

void func_ov004_021f3cf0(void) {
    Network *list;
    int count;
    int i;

    data_ov004_0229398c++;
    if (data_ov004_0229398c < 300) {
        return;
    }
    func_ov004_021f8924();
    count = func_ov004_021f7a78(&list);
    if (count == 0) {
        data_ov004_02293988 = 2;
        func_ov004_021fa638(0xf, 1, 1, -1, 0);
        func_ov004_021f8988(0x12);
        func_ov004_021e340c();
        func_ov004_021e7744(func_ov004_021f3ae4);
        return;
    }
    for (i = 0; i < count; i++) {
        if (list[i].security != 2) {
            break;
        }
    }
    if (i == count) {
        data_ov004_02293988 = 3;
        func_ov004_021fa638(0xe, 1, 1, -1, 0);
        func_ov004_021f8988(0x12);
        func_ov004_021e340c();
        func_ov004_021e7744(func_ov004_021f3ae4);
        return;
    }
    data_ov004_02293988 = 1;
    func_ov004_021f8988(0xf);
    func_ov004_021e7744(func_ov004_021f3c5c);
}
