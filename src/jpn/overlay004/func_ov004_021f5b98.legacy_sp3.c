#include "ov004_wifi.h"

extern unsigned char data_ov004_022939ac;

void func_ov004_021f5b98(void) {
    int value;

    data_ov004_022939ac++;
    if (data_ov004_022939ac < 0xb4) {
        return;
    }
    func_ov004_021e76cc(0, &value);
    switch (func_ov004_021e76a4()) {
    case 0:
        break;
    case 1:
        if (value != 0) {
            func_ov004_021e7744(func_ov004_021e8484);
            return;
        }
        break;
    }
    func_ov004_021e7744(func_ov004_021f5cd4);
}
