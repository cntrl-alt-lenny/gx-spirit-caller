#include "../game/card_service.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

/* 2 when the program did not start from the game card (guess: from download play). */
#define BOOT_SOURCE (*(unsigned short *)0x027ffc40)
#define BOOT_WITHOUT_CARD 2
#define CARD_FIFO_TAG 11

extern char gCartridgeRomOffset[];    /* the end of gCartridgeState, so of the thread's stack */
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));

static inline void FillMem(void *dst, unsigned int value, unsigned int size) {
    MIi_CpuClearFast(value, dst, size);
}

static inline void InitQueue(OSThreadQueue *queue) {
    queue->head = queue->tail = 0;
}

void CARDi_InitCommon(void) {
    CardService *service = &gCartridgeState;

    service->holderId = CARD_NO_HOLDER;
    service->lockDepth = 0;
    service->resource = CARD_RESOURCE_NONE;
    service->request = &gCardRequest;
    FillMem(&gCardRequest, 0, sizeof(gCardRequest));
    DC_FlushRange(&gCardRequest, sizeof(gCardRequest));
    if (BOOT_SOURCE != BOOT_WITHOUT_CARD) {
        /* keep a copy of the ROM header */
        MI_CpuCopyBytes((void *)0x027ffe00, (void *)0x027ffa80, 0x160);
    }
    InitQueue(&service->lockQueue);
    InitQueue(&service->busyQueue);
    service->taskPriority = 4;
    OS_CreateThread(&service->taskThread, CARDi_TaskThread, 0, gCartridgeRomOffset,
        sizeof(service->taskStack), service->taskPriority);
    OS_WakeupThreadDirect(&service->taskThread);
    PXI_SetFifoRecvCallback(CARD_FIFO_TAG, (void (*)(int, unsigned int, int))CARDi_OnFifoRecv);
    if (BOOT_SOURCE != BOOT_WITHOUT_CARD) {
        CARD_Enable(1);
    }
}
