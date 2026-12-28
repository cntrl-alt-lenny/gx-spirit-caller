#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void func_02000b60(void *unused);
extern void CARDi_SetTask(void (*task)(void *));
extern void CARDi_RequestStreamCommandCore(void *core);

typedef struct {
    int *head;
    char pad4[0x1c - 4];
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
    int f3c;
    char pad40[0x104 - 0x40];
    int f104;
    char pad108[0x10c - 0x108];
    int queue[2];
    unsigned int flags;
} Core;

typedef struct {
    int pad0;
    int f4;
} Other;

extern Core gCartridgeState;
extern Other gOsThreadInfo;

int CARDi_RequestStreamCommand(int src, int dst, int length, int callback, int arg, int async,
    int type, int retry, int mode) {
    Core *const p = &gCartridgeState;
    int irq;

    func_02000b60((void *)0x02000c1c);
    irq = OS_DisableIrq();
    if (p->flags & 4) {
        do {
            OS_SleepThread(p->queue);
        } while (p->flags & 4);
    }
    p->flags |= 4;
    p->f38 = callback;
    p->f3c = arg;
    OS_RestoreIrq(irq);
    p->f1c = src;
    p->f20 = dst;
    p->f24 = length;
    p->f2c = type;
    p->f30 = retry;
    p->f34 = mode;
    if (async != 0) {
        CARDi_SetTask((void (*)(void *)) CARDi_RequestStreamCommandCore);
        return 1;
    }
    gCartridgeState.f104 = gOsThreadInfo.f4;
    CARDi_RequestStreamCommandCore(p);
    if (*p->head == 0) {
        return 1;
    }
    return 0;
}
