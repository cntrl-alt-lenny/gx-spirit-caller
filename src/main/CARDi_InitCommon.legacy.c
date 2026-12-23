/* CARDi_InitCommon: set up the card state and start its thread.
 *
 * lockOwner and lockRef are volatile because threads share them: CARDi_LockResource
 * sleeps until the owner is -3 (free), then takes the lock and counts it up,
 * and CARDi_UnlockResource, run by the holder, counts down and frees it.
 * CARDi_LockResource already declares the owner volatile for the same reason. */
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_sync.h>

typedef struct {
    int words[24];
} CardArg;

typedef struct {
    void *head;
    void *tail;
} ThreadQueue;

typedef struct {
    CardArg *cmd;
    int field_4;
    volatile int lockOwner;
    volatile int lockRef;
    ThreadQueue lockQueue;
    int lockTarget;
    char pad_1c[0x28];
    char thread[0xc4];
    int priority;
    ThreadQueue busyQueue;
} CardCommon;

extern CardCommon data_021a84c0;
extern CardArg data_021a8460;
extern char data_021a8ae0[];
extern void func_02094688(const void *src, void *dst, unsigned int n);
extern void PXI_SetFifoRecvCallback(int a, void *fn);
extern void CARD_Enable(int a);
extern void CARDi_TaskThread(void);
extern void CARDi_OnFifoRecv(void);

static inline void FillMem(void *dst, unsigned int value, unsigned int size) {
    MIi_CpuClearFast(value, dst, size);
}

static inline void InitQueue(ThreadQueue *q) {
    q->head = q->tail = 0;
}

void CARDi_InitCommon(void) {
    CardCommon *p = &data_021a84c0;
    p->lockOwner = -3;
    p->lockRef = 0;
    p->lockTarget = 0;
    p->cmd = &data_021a8460;
    FillMem(&data_021a8460, 0, sizeof(data_021a8460));
    DC_FlushRange(&data_021a8460, sizeof(data_021a8460));
    if (*(unsigned short *)0x027ffc40 != 2) {
        func_02094688((void *)0x027ffe00, (void *)0x027ffa80, 0x160);
    }
    InitQueue(&p->lockQueue);
    InitQueue(&p->busyQueue);
    p->priority = 4;
    OS_CreateThread(p->thread, CARDi_TaskThread, 0, data_021a8ae0, 0x400, p->priority);
    OS_WakeupThreadDirect(p->thread);
    PXI_SetFifoRecvCallback(0xb, CARDi_OnFifoRecv);
    if (*(unsigned short *)0x027ffc40 != 2) {
        CARD_Enable(1);
    }
}
