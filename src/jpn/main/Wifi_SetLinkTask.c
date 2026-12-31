#include "../game/wifi_session.h"

struct LinkTask;

void Wifi_SetLinkTask(struct LinkTask *task) {
    gWifiLinkTask = task;
}
