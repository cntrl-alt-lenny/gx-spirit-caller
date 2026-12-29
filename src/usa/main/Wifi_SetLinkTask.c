#include "../game/wifi_session.h"

extern LinkTask *gWifiLinkTask;

struct LinkTask;

void Wifi_SetLinkTask(struct LinkTask *task) {
    gWifiLinkTask = task;
}
