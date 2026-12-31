#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* In a match: packs the waiting messages once the last packet has gone to everyone, and sends it.
 * Player 0 sends to all, the others to player 0 alone. */
void Wifi_SendQueuedMessages(LinkTask *task, int capacity) {
    int size;

    task->wasMatchConnected = 0;
    if (Wifi_IsMatchConnected(Wifi_GetSession()) == 0) {
        return;
    }

    if (task->pendingMask == 0) {
        LinkSendList *list = SendQueue_GetCurrent();

        task->sendSize = Wifi_PackSendQueue(list, task->sendBuffer, capacity);
        if (task->sendSize != 0) {
            if (Link_GetLocalPlayerId() != 0) {
                task->pendingMask = 1;
            } else {
                task->pendingMask = Wifi_GetPlayerMask(Wifi_GetSession());
            }
        }
    }

    size = task->sendSize;
    if (size != 0) {
        WifiSession *session = Wifi_GetSession();
        int sent = Wifi_TrySendReliable(session, task->pendingMask, task->sendBuffer, size);

        task->pendingMask = task->pendingMask & ~sent;
    }

    task->wasMatchConnected = 1;
}
