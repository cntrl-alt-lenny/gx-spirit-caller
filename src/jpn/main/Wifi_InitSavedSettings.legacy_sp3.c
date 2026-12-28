#include "../game/wifi_settings.h"

extern int Dwc_InitLibrary(void *self);
extern int gWifiUserInfoStatus;

int Wifi_InitSavedSettings(WifiSettingsAlloc alloc, WifiSettingsFree finish, int unused2) {
    void *p = alloc(0x700, 0x20);
    int x;
    if (p == 0) return -1;
    x = Dwc_InitLibrary(p);
    gWifiUserInfoStatus = x;
    finish(p);
    return x;
}
