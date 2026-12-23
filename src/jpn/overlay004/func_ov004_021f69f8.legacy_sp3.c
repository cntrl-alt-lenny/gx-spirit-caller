#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b8;

void func_ov004_021f69f8(void)
{
    if (func_ov004_021feac4(0))
        return;
    if (data_ov004_022939b8 == 2) {
        if (func_ov004_021feac4(1))
            return;
    }
    if (!func_ov004_021e343c())
        return;
    func_ov004_021f9af8();
    func_ov004_021e2ddc();
    func_ov004_021fed98(0);
    if (data_ov004_022939b8 == 2 || data_ov004_022939b8 == 3) {
        func_ov004_021e35dc();
        func_ov004_021ff5d4(1, 1);
    }
    func_ov004_021ff5d4(0, 0x15);
    if (data_ov004_022939b8 == 2) {
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021f4e50);
    } else if (data_ov004_022939b8 == 3) {
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021f6758);
    } else {
        func_ov004_021e7730(0, 0);
        func_ov004_021e7744(func_ov004_021f6340);
    }
}
