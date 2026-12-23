#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c08;

extern int func_0203cb40(void);
extern char *DWCi_BACKUPlGetWifi(void);

void func_ov004_021f5a2c(void) {
    WirelessSettings *settings = func_ov004_021f8298();

    if (func_0203cb40() == 0) {
        return;
    }
    func_02094688(DWCi_BACKUPlGetWifi(), settings->pages[0].owner, 0xe);
    func_02094688(DWCi_BACKUPlGetWifi(), settings->pages[1].owner, 0xe);
    func_ov004_021e2ff0();
    func_ov004_021feff8(0);
    func_ov004_021ff834(0, 0x15);
    if (data_ov004_02293c08 == 0) {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021f016c);
    } else {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021f60a0);
    }
}
