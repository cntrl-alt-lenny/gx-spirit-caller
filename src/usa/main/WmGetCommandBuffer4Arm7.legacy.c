#include "../game/thread_ops.h"
#include "../game/message_queues.h"
#include "../game/wireless_library.h"

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

struct OSMessageQueue;

WmCommandBuffer *WmGetCommandBuffer4Arm7(void) {
    void *msg;

    if (OS_ReceiveMessage(&gWmCommandBufferQueue, &msg, 0) == 0) {
        return 0;
    }
    DC_InvalidateRange(msg, 2);
    if (((WmCommandBuffer *)msg)->command & WM_COMMAND_BUFFER_FREE) {
        return msg;
    }
    OS_JamMessage(&gWmCommandBufferQueue, msg, 1);
    return 0;
}
