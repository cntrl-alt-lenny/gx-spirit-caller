#include "ov004_wifi.h"

extern unsigned char data_ov004_022939a8;

extern int func_0203caf0(void);
extern char *func_02043a1c(void);

void func_ov004_021f57cc(void) {
    WirelessSettings *settings = func_ov004_021f8038();

    if (func_0203caf0() == 0) {
        return;
    }
    func_02094688(func_02043a1c(), settings->pages[0].owner, 0xe);
    func_02094688(func_02043a1c(), settings->pages[1].owner, 0xe);
    func_ov004_021e2ddc();
    func_ov004_021fed98(0);
    func_ov004_021ff5d4(0, 0x15);
    if (data_ov004_022939a8 == 0) {
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021eff0c);
    } else {
        func_ov004_021e7730(0, 1);
        func_ov004_021e7744(func_ov004_021f5e40);
    }
}
