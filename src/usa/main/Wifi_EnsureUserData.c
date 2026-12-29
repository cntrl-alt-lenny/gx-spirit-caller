#include "../game/wifi_link.h"
#include "../game/save.h"
extern int Wifi_EnsureUserRecord(struct DwcUserData *userData, int gameCode);

int Wifi_EnsureUserData(void) {
    return Wifi_EnsureUserRecord(&gSave.dwcUserData, 0x4159584a);
}
