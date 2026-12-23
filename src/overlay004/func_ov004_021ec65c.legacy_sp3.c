#include "ov004_wifi.h"

extern unsigned char data_ov004_02293ba8;
extern void func_ov004_021ec71c(void);

void func_ov004_021ec65c(void) {
    data_ov004_02293ba8++;
    if (data_ov004_02293ba8 < 0x78) {
        return;
    }
    func_ov004_021e7958(func_ov004_021ec71c);
}
