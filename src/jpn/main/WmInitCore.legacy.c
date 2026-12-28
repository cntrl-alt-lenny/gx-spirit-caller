#include "../game/message_queues.h"

#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/pxi.h>

#include "../game/wireless_library.h"

#define COMMAND_BUFFER_STRIDE 0x100
#define COMMAND_BUFFERS 10
#define WM_FIFO_CHANNEL 10

extern u8 gWmCommandBufferMessages[];
extern u16 gWmCommandBuffers[];
extern void MI_DmaFill32(unsigned int dmaNo, void *src, unsigned int value, unsigned int size);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void WmClearFifoRecvFlag(void);
extern void WmReceiveFifo(int tag, WmEvent *event, int flag);

int WmInitCore(u8 *memory, unsigned int dma, unsigned int size) {
    unsigned int irq;
    int i;
    int j;
    u16 *command;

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
    if (PXI_IsCallbackReady(WM_FIFO_CHANNEL, 1) == 0) {
        OS_RestoreIrq(irq);
        return WM_ERRCODE_WM_DISABLE;
    }
    DC_InvalidateRange(memory, size);
    MI_DmaFill32(dma, memory, 0, size);
    gWmSystemWork = (WmWork *)memory;
    gWmSystemWork->unk000 = memory + 0x200;
    gWmSystemWork->status = (WmStatus *)((u8 *)gWmSystemWork->unk000 + 0x300);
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
    OS_InitMessageQueue(&gWmCommandBufferQueue, gWmCommandBufferMessages, COMMAND_BUFFERS);
    for (command = gWmCommandBuffers, j = 0; j < COMMAND_BUFFERS; j++) {
        *command = WM_COMMAND_BUFFER_FREE;
        DC_StoreRange(command, 2);
        OS_SendMessage(&gWmCommandBufferQueue, command, 1);
        command += COMMAND_BUFFER_STRIDE / sizeof(*command);
    }
    PXI_SetFifoRecvCallback(WM_FIFO_CHANNEL, (void (*)(int, unsigned int, int))WmReceiveFifo);
    gWmInitialized = 1;
    OS_RestoreIrq(irq);
    return WM_ERRCODE_SUCCESS;
}
