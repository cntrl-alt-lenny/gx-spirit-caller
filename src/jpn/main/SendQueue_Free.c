#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

extern LinkSendList *gCurrentSendQueue;

/* Frees the list with its messages; there is no current list then. */
void SendQueue_Free(LinkSendList *list) {
    if (list != 0) {
        void (*freeBlock)(void *block) = list->free;
        SendQueue_Clear(list);
        freeBlock(list);
    }
    gCurrentSendQueue = 0;
}
