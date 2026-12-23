#include "ov004_wifi.h"

extern unsigned char data_ov004_0229390c;
extern unsigned char data_ov004_02293910;
extern void DWCi_BM_GetWiFiInfo(ConsoleIdentity *rec);

void func_ov004_021e9cdc(void) {
    ConsoleIdentity rec;

    switch (func_ov004_021e349c()) {
    case 0:
        func_ov004_021f8988(7);
        break;
    case 1:
        DWCi_BM_GetWiFiInfo(&rec);
        if (data_ov004_0229390c != 0 && rec.id == 0) {
            func_ov004_021f8988(9);
            func_ov004_021e3468(-1);
            return;
        }
        func_ov004_021f8988(6);
        func_ov004_021e9a30();
        data_ov004_02293910 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7744(func_ov004_021e9cb4);
}
