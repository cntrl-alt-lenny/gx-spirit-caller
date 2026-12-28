#include <nitro/mi.h>
#include "../game/wifi_session.h"

extern int SendQueue_Alloc(LinkSendList *list, int size);     /* list->alloc(size, 4) */
extern void Wifi_ProcessFlaggedNodesAtPositionZero(LinkSendList *list);              /* drops discardable messages */

/* A cleared block. If there is no room, discardable messages go first. */
void *SendQueue_AllocCleared(LinkSendList *list, int size) {
    void *block = (void *)SendQueue_Alloc(list, size);

    if (block == 0) {
        Wifi_ProcessFlaggedNodesAtPositionZero(list);
        block = (void *)SendQueue_Alloc(list, size);
        if (block == 0) {
            goto done;
        }
    }
    MI_CpuFill8(block, 0, size);
done:
    return block;
}
