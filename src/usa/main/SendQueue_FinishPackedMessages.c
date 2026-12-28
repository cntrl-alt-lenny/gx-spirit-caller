#include "../game/wifi_session.h"

extern void SendQueue_NotifyMessageResult(LinkMessage *message, int result);
extern void SendQueue_RemoveMessage(LinkSendList *list, LinkMessage *message);

/* Removes the messages that are packed completely, from the oldest up to the first that is not. */
void SendQueue_FinishPackedMessages(LinkSendList *list) {
    LinkMessage *message;
    LinkMessage *next;

    for (message = list->oldest; message != 0; message = next) {
        next = message->newer;
        if (message->sent < message->size) {
            return;
        }
        SendQueue_NotifyMessageResult(message, LINK_MESSAGE_SENT);
        SendQueue_RemoveMessage(list, message);
    }
}
