#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* The task of the link ends itself at its next step. */
void Wifi_RequestLinkTaskStop(void) {
    LinkTask *task = Wifi_GetLinkTask();

    if (task != 0) {
        task->isStopRequested = 1;
    }
}
