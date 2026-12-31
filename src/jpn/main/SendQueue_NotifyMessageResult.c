#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* Tells the owner of a message what became of it: `result` is LINK_MESSAGE_SENT or _DISCARDED. */
void SendQueue_NotifyMessageResult(LinkMessage *message, int result) {
    void (*done)(int, int, unsigned short, unsigned short) = message->done;

    if (done == 0) {
        return;
    }
    done(result, message->id, message->channel, message->sender);
}
