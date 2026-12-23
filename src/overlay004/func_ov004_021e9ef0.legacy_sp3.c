#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b6c;
extern unsigned char data_ov004_02293b70;
extern void DWCi_BM_GetWiFiInfo(ConsoleIdentity *rec);

void func_ov004_021e9ef0(void) {
    ConsoleIdentity rec;

    switch (func_ov004_021e36b0()) {
    case 0:
        func_ov004_021f8be8(7);
        break;
    case 1:
        DWCi_BM_GetWiFiInfo(&rec);
        if (data_ov004_02293b6c != 0 && rec.id == 0) {
            func_ov004_021f8be8(9);
            func_ov004_021e367c(-1);
            return;
        }
        func_ov004_021f8be8(6);
        func_ov004_021e9c44();
        data_ov004_02293b70 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7958(func_ov004_021e9ec8);
}
