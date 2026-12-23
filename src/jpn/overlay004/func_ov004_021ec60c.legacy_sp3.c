#include "ov004_wifi.h"

extern unsigned char data_ov004_02293948;

void func_ov004_021ec60c(void) {
    data_ov004_02293948 = 0;
    func_ov004_021ec588();
    func_ov004_021e3c34();
    func_ov004_021e37f8(0x23);
    func_ov004_021f8988(0x10);
    func_ov004_021e7744(func_ov004_021ec54c);
}
