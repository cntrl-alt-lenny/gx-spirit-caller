#include "../game/wifi_session.h"

extern void SendQueue_RemoveMessage(LinkSendList *list, LinkMessage *message);

/* Removes all messages, the newest first. */
void SendQueue_Clear(LinkSendList *list) {
    LinkMessage *message = list->newest;

    while (message != 0) {
        LinkMessage *older = message->older;
        SendQueue_RemoveMessage(list, message);
        message = older;
    }
}
