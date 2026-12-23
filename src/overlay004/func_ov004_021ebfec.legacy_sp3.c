#include "ov004_wifi.h"

extern unsigned short data_ov004_02293ba0;

void func_ov004_021ebfec(void) {
    func_ov004_021ec2d4();
    func_ov004_021ec2d0();
    func_ov004_021ec274();
    data_ov004_02293ba0++;
    if (data_ov004_02293ba0 < 0x438) {
        return;
    }
    func_ov004_021f8b84();
    func_ov004_021e7958(func_ov004_021ec230);
}
