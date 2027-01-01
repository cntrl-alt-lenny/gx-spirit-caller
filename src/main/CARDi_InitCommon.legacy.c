#include "game/cartridge_state.h"
#include "game/pxi_callbacks.h"
#include "game/card_service.h"
#include "game/rom_header.h"
#include "game/shared_work.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

/* Cartridge_GetHeaderCopy gives it out. */
#define ROM_HEADER_COPY ((void *)0x027ffa80)

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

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
        MI_CpuCopyBytes(RUNNING_ROM_HEADER, ROM_HEADER_COPY, ROM_HEADER_SIZE);
    }
    InitQueue(&service->lockQueue);
    InitQueue(&service->busyQueue);
    service->taskPriority = 4;
    OS_CreateThread(&service->taskThread, CARDi_TaskThread, 0, &gCartridgeRomOffset,
        sizeof(service->taskStack), service->taskPriority);
    OS_WakeupThreadDirect(&service->taskThread);
    PXI_SetFifoRecvCallback(PXI_TAG_CARD, (void (*)(int, unsigned int, int))CARDi_OnFifoRecv);
    if (BOOT_SOURCE != BOOT_WITHOUT_CARD) {
        CARD_Enable(1);
    }
}
