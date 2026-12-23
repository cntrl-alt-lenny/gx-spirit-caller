#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b8c;
extern void func_ov004_021eb288(void);

void func_ov004_021eb350(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    func_ov004_021e36c4();
    if (data_ov004_02293b8c == 0) {
        func_ov004_021fec44(3, 1, 1, 8);
    }
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021eb288);
}
