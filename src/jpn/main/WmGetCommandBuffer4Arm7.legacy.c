#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

extern struct OSMessageQueue gWmCommandBufferQueue;
struct OSMessageQueue;
extern int OS_JamMessage(struct OSMessageQueue *queue, void *value, int flagarg);

unsigned short *WmGetCommandBuffer4Arm7(void) {
    unsigned short *msg;
    if (OS_ReceiveMessage(&gWmCommandBufferQueue, &msg, 0) == 0) {
        return 0;
    }
    DC_InvalidateRange(msg, 2);
    if (*msg & 0x8000) {
        return msg;
    }
    OS_JamMessage(&gWmCommandBufferQueue, msg, 1);
    return 0;
}
