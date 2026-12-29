#include "../game/wifi_link.h"
#include <nitro/mi.h>
#include "../game/wifi_session.h"

/*
 * SendQueue_Alloc  list->alloc(size, 4)
 * Wifi_ProcessFlaggedNodesAtPositionZero  drops discardable messages
 */

/* A cleared block. If there is no room, discardable messages go first. */
void *SendQueue_AllocCleared(LinkSendList *list, int size) {
    void *block = SendQueue_Alloc(list, size);

    if (block == 0) {
        Wifi_ProcessFlaggedNodesAtPositionZero(list);
        block = SendQueue_Alloc(list, size);
        if (block == 0) {
            goto allocationFailed;
        }
    }
    MI_CpuFill8(block, 0, size);
allocationFailed:
    return block;
}
