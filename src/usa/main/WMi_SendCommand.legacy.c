#include "../game/message_queues.h"

#include <nitro/os_cache.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

#include "../game/wireless_library.h"

extern unsigned short *WmGetCommandBuffer4Arm7(void);

/* The command occupies the first halfword. Word arguments start at byte 4. */
int WMi_SendCommand(int command, unsigned short count, ...) {
    int *argument;
    int i;
    int result;
    unsigned short *buffer = WmGetCommandBuffer4Arm7();

    if (buffer == 0) {
        return WM_ERRCODE_FIFO_ERROR;
    }
    *buffer = (unsigned short)command;
    argument = (int *)(((int)&count) & ~3) + 1;
    for (i = 0; i < count; i++) {
        argument++;
        ((int *)(buffer + 2))[i] = argument[-1];
    }
    DC_StoreRange(buffer, 0x100);
    result = PXI_SendWordByFifo(0xa, (int)buffer, 0);
    OS_SendMessage(&gWmCommandBufferQueue, buffer, 1);
    return (result < 0) ? WM_ERRCODE_FIFO_ERROR : WM_ERRCODE_OPERATING;
}
