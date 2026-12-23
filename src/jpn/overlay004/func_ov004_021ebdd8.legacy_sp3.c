#include "ov004_wifi.h"

extern unsigned short data_ov004_02293940;

void func_ov004_021ebdd8(void) {
    func_ov004_021ec094();
    func_ov004_021ec090();
    func_ov004_021ec060();
    data_ov004_02293940++;
    if (data_ov004_02293940 < 0x438) {
        return;
    }
    func_ov004_021f8924();
    func_ov004_021e7744(func_ov004_021ec01c);
}
