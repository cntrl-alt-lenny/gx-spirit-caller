/* The card thread shares the request buffer with callers. A caller can take
 * the same resource repeatedly. The last release wakes the waiting threads. */
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

typedef struct {
    int unk00[24];
} CardRequest;

typedef struct {
    void *first;
    void *last;
} CardWaiters;

typedef struct {
    CardRequest *request;
    int commandNumber;
    volatile int holderId;             /* +08, -3 when free */
    volatile int claimDepth;
    CardWaiters waitingForRelease;
    int resourceId;
    char unk1c[0x28];
    char taskThread[0xc4];
    int taskPriority;
    CardWaiters waitingForCompletion;  /* +10c, CARDi_WaitAsync sleeps here */
} CardService;

extern CardService gCartridgeState;
extern CardRequest data_021a8460;
extern char data_021a8ae0[];
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern void PXI_SetFifoRecvCallback(int slot, void *value);
extern void CARD_Enable(int enabled);
extern void CARDi_TaskThread(void);
extern void CARDi_OnFifoRecv(int a, int b, int c);

static inline void FillMem(void *dst, unsigned int value, unsigned int size) {
    MIi_CpuClearFast(value, dst, size);
}

static inline void InitQueue(CardWaiters *q) {
    q->first = q->last = 0;
}

void CARDi_InitCommon(void) {
    CardService *p = &gCartridgeState;
    p->holderId = -3;
    p->claimDepth = 0;
    p->resourceId = 0;
    p->request = &data_021a8460;
    FillMem(&data_021a8460, 0, sizeof(data_021a8460));
    DC_FlushRange(&data_021a8460, sizeof(data_021a8460));
    if (*(unsigned short *)0x027ffc40 != 2) {
        func_02094688((void *)0x027ffe00, (void *)0x027ffa80, 0x160);
    }
    InitQueue(&p->waitingForRelease);
    InitQueue(&p->waitingForCompletion);
    p->taskPriority = 4;
    OS_CreateThread(p->taskThread, CARDi_TaskThread, 0, data_021a8ae0, 0x400, p->taskPriority);
    OS_WakeupThreadDirect(p->taskThread);
    PXI_SetFifoRecvCallback(0xb, CARDi_OnFifoRecv);
    if (*(unsigned short *)0x027ffc40 != 2) {
        CARD_Enable(1);
    }
}
