#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b68;
extern void func_ov004_021e905c(void);

void func_ov004_021e9134(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    func_ov004_021e36c4();
    if (data_ov004_02293b68 == 0) {
        func_ov004_021fec44(3, 1, 1, 8);
    }
    func_ov004_021fec44(3, 0, 0x15, 8);
    func_ov004_021e7958(func_ov004_021e905c);
}
