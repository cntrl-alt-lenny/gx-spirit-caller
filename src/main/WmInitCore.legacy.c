#include "game/pxi_callbacks.h"
#include "game/wm_operations.h"
#include "game/message_queues.h"

#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

#include "game/wireless_library.h"

extern void MI_DmaFill32(unsigned int dmaNo, void *src, unsigned int value, unsigned int size);

/* Starts the wireless library in the caller's `memory` (a multiple of 32, cleared here). The work
 * area comes first, then the areas that it points to: shared work, status, 0x100 unknown bytes and
 * the event buffer. Also fills the queue of free command buffers and opens the channel to the other
 * processor. Returns WM_ERRCODE_... */
int WmInitCore(u8 *memory, unsigned int dma, unsigned int size) {
    unsigned int irq;
    int i;
    int j;
    WmCommandBuffer *command;

    irq = OS_DisableIrq();
    if (gWmInitialized != 0) {
        OS_RestoreIrq(irq);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (memory == 0) {
        OS_RestoreIrq(irq);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (dma > 3) {
        OS_RestoreIrq(irq);
        return WM_ERRCODE_INVALID_PARAM;
    }
    if ((unsigned int)memory & 0x1f) {
        OS_RestoreIrq(irq);
        return WM_ERRCODE_INVALID_PARAM;
    }
    PXI_Init();
    if (PXI_IsCallbackReady(PXI_TAG_WIRELESS, 1) == 0) {
        OS_RestoreIrq(irq);
        return WM_ERRCODE_WM_DISABLE;
    }
    DC_InvalidateRange(memory, size);
    MI_DmaFill32(dma, memory, 0, size);
    gWmSystemWork = (WmWork *)memory;
    gWmSystemWork->sharedWork = memory + 0x200;
    gWmSystemWork->status = (WmStatus *)((u8 *)gWmSystemWork->sharedWork + 0x300);
    gWmSystemWork->unk00c = gWmSystemWork->status + 1;
    gWmSystemWork->eventBuffer = (WmEvent *)((u8 *)gWmSystemWork->unk00c + 0x100);
    WmClearFifoRecvFlag();
    gWmSystemWork->dma = dma;
    gWmSystemWork->connectedAids = 0;
    gWmSystemWork->aid = 0;
    for (i = 0; i < WM_PORT_COUNT; i++) {
        gWmSystemWork->portCallbacks[i] = 0;
        gWmSystemWork->portArgs[i] = 0;
    }
    OS_InitMessageQueue(&gWmCommandBufferQueue, gWmCommandBufferMessages, WM_COMMAND_BUFFERS);
    for (command = gWmCommandBuffers, j = 0; j < WM_COMMAND_BUFFERS; j++) {
        command->command = WM_COMMAND_BUFFER_FREE;
        DC_StoreRange(command, 2);
        OS_SendMessage(&gWmCommandBufferQueue, command, 1);
        command++;
    }
    PXI_SetFifoRecvCallback(PXI_TAG_WIRELESS, (void (*)(int, unsigned int, int))WmReceiveFifo);
    gWmInitialized = 1;
    OS_RestoreIrq(irq);
    return WM_ERRCODE_SUCCESS;
}
