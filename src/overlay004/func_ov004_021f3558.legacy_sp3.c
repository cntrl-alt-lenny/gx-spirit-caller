#include "ov004_wifi.h"

extern unsigned char data_ov004_02293be0;
extern void func_ov004_021f3618(void);

void func_ov004_021f3558(void) {
    data_ov004_02293be0++;
    if (data_ov004_02293be0 < 0x78) {
        return;
    }
    func_ov004_021e7958(func_ov004_021f3618);
}
