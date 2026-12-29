#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* Takes a message out of the list and frees it, with its data unless that is to be kept. */
void SendQueue_RemoveMessage(LinkSendList *list, LinkMessage *message) {
    if (message->newer != 0) {
        message->newer->older = message->older;
    } else if (list->newest == message) {
        list->newest = message->older;
    }
    if (message->older != 0) {
        message->older->newer = message->newer;
    } else if (&list->oldest != 0 && list->oldest == message) {
        list->oldest = message->newer;
    }
    if (!(message->flags & LINK_MESSAGE_KEEP_DATA)) {
        SendQueue_FreeBlock(list, message->data);
    }
    SendQueue_FreeBlock(list, message);
}
