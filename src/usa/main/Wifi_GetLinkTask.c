#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

extern LinkTask *gWifiLinkTask;

LinkTask *Wifi_GetLinkTask(void) {
    return gWifiLinkTask;
}
