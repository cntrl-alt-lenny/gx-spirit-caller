#include "ov004_wifi.h"

struct DwcConsoleId;
extern int DWCi_AUTH_GetNewWiFiInfo(struct DwcConsoleId *rec);
extern unsigned char *DWCi_BACKUPlConvWifiInfo(struct DwcConsoleId *id);

void Ov004_EraseAllSettings(void) {
    ConsoleIdentity rec;
    int i;
    int k;
    void *id;

    MIi_CpuClear16(0, gOv004_Settings, 0x400);
    for (i = 0; i < 3; i++) {
        gOv004_Settings->pages[i].data.status = 0xff;
    }
    DWCi_AUTH_GetNewWiFiInfo(&rec);
    id = DWCi_BACKUPlConvWifiInfo(&rec);
    for (i = 0; i < 2; i++) {
        MI_CpuCopyBytes(id, gOv004_Settings->pages[i].owner, 0xe);
    }
    for (k = 0; k < 4; k++) {
        Ov004_WriteSettingsPage(k);
    }
}
