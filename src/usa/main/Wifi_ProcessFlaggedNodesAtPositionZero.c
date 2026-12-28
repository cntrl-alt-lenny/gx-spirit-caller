#include "../game/wifi_session.h"

extern void SendQueue_NotifyMessageResult(LinkMessage *message, int result);
extern void SendQueue_RemoveMessage(LinkSendList *list, LinkMessage *message);

/* Makes room: drops the discardable messages of which nothing is sent yet, the newest first. */
void Wifi_ProcessFlaggedNodesAtPositionZero(LinkSendList *list) {
    LinkMessage *message;
    if (list == 0) return;
    message = list->newest;
    if (message == 0) return;
    do {
        LinkMessage *older = message->older;
        if ((message->flags & LINK_MESSAGE_DISCARDABLE) && message->sent == 0) {
            SendQueue_NotifyMessageResult(message, LINK_MESSAGE_DISCARDED);
            SendQueue_RemoveMessage(list, message);
        }
        message = older;
    } while (message != 0);
}
