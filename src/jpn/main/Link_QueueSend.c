#include "../game/wifi_session.h"

/* Adds a message to the list; returns its id, or -1. */
int Link_QueueSend(LinkSendList *list, unsigned short channel, int sender, int flags, int size,
                  void *data, void (*done)(int, int, unsigned short, unsigned short)) {
    LinkMessage *message;

    if (list == 0) {
        return -1;
    }
    message = SendQueue_AllocCleared(list, sizeof(LinkMessage));
    if (message == 0) {
        return -1;
    }
    message->id = list->nextId;
    message->channel = channel;
    message->sender = sender;
    message->flags = flags;
    message->sent = 0;
    message->size = size;
    message->data = data;
    message->done = done;
    message->newer = 0;
    message->older = list->newest;
    if (list->newest != 0) {
        list->newest->newer = message;
    }
    list->newest = message;
    if (&list->oldest != 0 && list->oldest == 0) {
        list->oldest = message;
    }
    list->nextId++;
    if (list->nextId == -1) {
        list->nextId++;
    }
    return message->id;
}
