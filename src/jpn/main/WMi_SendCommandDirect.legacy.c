#include "../game/message_queues.h"

/* WMi_SendCommandDirect: looks up a0 via WmGetCommandBuffer4Arm7 (returns char* per
 * its existing definition in WmGetCommandBuffer4Arm7.c-style callers); bails
 * with 8 if not found. Otherwise refreshes/registers it via 3
 * helpers and reports 8 or 2 depending on the last helper's sign. */

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

extern unsigned short *WmGetCommandBuffer4Arm7(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

int WMi_SendCommandDirect(const void *command, int size) {
    unsigned short *result = WmGetCommandBuffer4Arm7();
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
