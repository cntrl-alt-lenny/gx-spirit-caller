#include "ov004_wifi.h"

extern int DWCi_AUTH_GetNewWiFiInfo(ConsoleIdentity *rec);
extern void *DWCi_BACKUPlConvWifiInfo(ConsoleIdentity *rec);

void func_ov004_021f7f44(void) {
    ConsoleIdentity rec;
    int i;
    int k;
    void *id;

    MIi_CpuClear16(0, data_ov004_022939d0, 0x400);
    for (i = 0; i < 3; i++) {
        data_ov004_022939d0->pages[i].data.status = 0xff;
    }
    DWCi_AUTH_GetNewWiFiInfo(&rec);
    id = DWCi_BACKUPlConvWifiInfo(&rec);
    for (i = 0; i < 2; i++) {
        func_02094688(id, data_ov004_022939d0->pages[i].owner, 0xe);
    }
    for (k = 0; k < 4; k++) {
        func_ov004_021f7dd4(k);
    }
}
