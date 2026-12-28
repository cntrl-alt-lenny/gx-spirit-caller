#include "../game/wifi_session.h"

void SendQueue_SetAllocator(LinkSendList *list, void *(*alloc)(int size, int align),
                   void (*free)(void *block)) {
    list->alloc = alloc;
    list->free = free;
}
