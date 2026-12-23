#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c10;
extern void func_ov004_021f6438(void);

void func_ov004_021f6378(void) {
    data_ov004_02293c10++;
    if (data_ov004_02293c10 < 0x78) {
        return;
    }
    func_ov004_021e7958(func_ov004_021f6438);
}
