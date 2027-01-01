#include "game/wifi_link.h"
#include <nitro/mi.h>
#include "game/wifi_session.h"

/*
 * SendQueue_Alloc  list->alloc(size, 4)
 * SendQueue_DropUnstartedDiscardableMessages  drops discardable messages
 */

static inline void *allocAfterDrop(LinkSendList *list, int size) {
    SendQueue_DropUnstartedDiscardableMessages(list);
    return SendQueue_Alloc(list, size);
}

/* A cleared block. If there is no room, discardable messages go first. */
void *SendQueue_AllocCleared(LinkSendList *list, int size) {
    void *block = SendQueue_Alloc(list, size);

    if (block != 0 || (block = allocAfterDrop(list, size)) != 0) {
        MI_CpuFill8(block, 0, size);
    }
    return block;
}
