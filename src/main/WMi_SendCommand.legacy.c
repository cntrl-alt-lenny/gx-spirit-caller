#include "game/message_queues.h"
#include "game/pxi_callbacks.h"

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

#include "game/wireless_library.h"

/* The command occupies the first halfword. Word arguments start at byte 4. */
int WMi_SendCommand(int command, unsigned short count, ...) {
    int *argument;
    int i;
    int result;
    WmCommandBuffer *buffer = WmGetCommandBuffer4Arm7();

    if (buffer == 0) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    buffer->command = (unsigned short)command;
    argument = (int *)(((int)&count) & ~3) + 1;
    for (i = 0; i < count; i++) {
        argument++;
        buffer->arguments[i] = argument[-1];
    }
    DC_StoreRange(buffer, sizeof(*buffer));
    result = PXI_SendWordByFifo(PXI_TAG_WIRELESS, (int)buffer, 0);
    OS_SendMessage(&gWmCommandBufferQueue, buffer, 1);
    return (result < 0) ? WM_ERRCODE_FIFO_ERROR : WM_ERRCODE_OPERATING;
}
