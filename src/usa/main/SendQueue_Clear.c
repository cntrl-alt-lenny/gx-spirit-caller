#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* Removes all messages, the newest first. */
void SendQueue_Clear(LinkSendList *list) {
    LinkMessage *message = list->newest;

    while (message != 0) {
        LinkMessage *older = message->older;
        SendQueue_RemoveMessage(list, message);
        message = older;
    }
}
