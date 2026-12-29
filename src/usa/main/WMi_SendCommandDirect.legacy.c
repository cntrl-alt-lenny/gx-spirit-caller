#include "../game/message_queues.h"
#include "../game/wm_records.h"

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

int WMi_SendCommandDirect(const void *command, int size) {
    WmCommandBuffer *result = WmGetCommandBuffer4Arm7();
    int r;

    if (result == 0) {
        return 8;
    }

    MI_CpuCopyBytes(command, result, size);
    DC_StoreRange(result, size);
    r = PXI_SendWordByFifo(0xa, (int)result, 0);
    OS_SendMessage(&gWmCommandBufferQueue, result, 1);

    return (r < 0) ? 8 : 2;
}
