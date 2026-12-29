#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

void Wifi_UpdateLinkTask(TaskNode *node) {
    LinkTask *self = (LinkTask *)node; /* node is the first member */

    if (self->isStopRequested != 0) {
        Task_EndNode(node);
        return;
    }
    Wifi_SendQueuedMessages(self, 0x400);
    Wifi_UpdateSession(Wifi_GetSession());
}
