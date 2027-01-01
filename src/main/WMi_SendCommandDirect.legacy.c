#include "game/message_queues.h"
#include "game/pxi_callbacks.h"
#include "game/wireless_library.h"
#include "game/wm_records.h"

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

/* Sends a command that is a record of its own, in a free command buffer. */
int WMi_SendCommandDirect(const void *command, int size) {
    WmCommandBuffer *buffer = WmGetCommandBuffer4Arm7();
    int sent;

    if (buffer == 0) {
        return WM_ERRCODE_FIFO_ERROR;
    }

    MI_CpuCopyBytes(command, buffer, size);
    DC_StoreRange(buffer, size);
    sent = PXI_SendWordByFifo(PXI_TAG_WIRELESS, (int)buffer, 0);
    OS_SendMessage(&gWmCommandBufferQueue, buffer, 1);

    return (sent < 0) ? WM_ERRCODE_FIFO_ERROR : WM_ERRCODE_OPERATING;
}
