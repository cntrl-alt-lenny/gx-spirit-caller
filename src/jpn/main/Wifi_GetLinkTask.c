#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

LinkTask *Wifi_GetLinkTask(void) {
    return gWifiLinkTask;
}
