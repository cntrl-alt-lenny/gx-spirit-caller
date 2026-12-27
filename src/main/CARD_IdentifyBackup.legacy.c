#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct {
    char pad[0x64];
    unsigned int flag;
} ctx_020919d8_t;

typedef struct Container {
    void *head;
    void *f04;
} Container;

typedef struct {
    int result;
    int f4;
    int f8;
    int fc;
    void *f10;
    int f14;
} Request;

typedef struct {
    Request *head;
    char pad4[0x38 - 4];
    void (*callback)(void *);
    void *argument;
    char pad40[0x104 - 0x40];
    int f104;
    int f108;
    Container queue;
    unsigned int flags;
    char pad118[8];
    int f120;
} Core;

typedef struct {
    int f0;
    int f4;
} Other;

extern Core gCartridgeState;
extern Other gOsThreadInfo;
extern void func_02000b60(int unused0);
extern void func_02093bfc(void);
extern void CARD_CheckEnabled(void);
extern void func_0209c364(int command);
extern int CARDi_Request(Core *p, int command, int count);

int CARD_IdentifyBackup(int a) {
    Core *p = &gCartridgeState;
    int irq;

    void (*callback)(void *);
    void *argument;

    func_02000b60(0x02000c1c);
    if (a == 0) {
        func_02093bfc();
    }
    CARD_CheckEnabled();
    irq = OS_DisableIrq();
    if (p->flags & 4) {
        do {
            OS_SleepThread(&p->queue);
        } while (p->flags & 4);
    }
    p->flags |= 4;
    p->callback = 0;
    p->argument = 0;
    OS_RestoreIrq(irq);
    func_0209c364(a);
    gCartridgeState.f104 = gOsThreadInfo.f4;
    CARDi_Request(p, 2, 1);
    p->head->fc = 0;
    p->head->f10 = &p->f120;
    p->head->f14 = 1;
    CARDi_Request(p, 6, 1);
    callback = p->callback;
    argument = p->argument;
    irq = OS_DisableIrq();
    p->flags &= ~0x4c;
    OS_WakeupThread(&p->queue);
    if (p->flags & 0x10) {
        OS_WakeupThreadDirect((ctx_020919d8_t *)((char *)p + 0x44));
    }
    OS_RestoreIrq(irq);
    if (callback != 0) {
        callback(argument);
    }
    return p->head->result == 0;
}
