#include <nitro/mi.h>

#include "../game/wifi_session.h"

extern LinkSendList *gCurrentSendQueue;

/* Makes the list the current one, with these two functions for its memory. Without a list it
 * allocates and clears one. */
void SendQueue_Create(LinkSendList *list, void *(*alloc)(int size, int align),
                      void (*free)(void *block)) {
    if (list == 0) {
        list = alloc(sizeof(LinkSendList), 4);
        if (list == 0) {
            return;
        }
        MI_CpuFill8(list, 0, sizeof(LinkSendList));
    }
    gCurrentSendQueue = list;
    SendQueue_SetAllocator(list, alloc, free);
}
