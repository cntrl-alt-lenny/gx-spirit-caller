#include <nitro/os_sync.h>

typedef struct {
    char pad0[0x40];
    int f40;
    char thread[0x104 - 0x44];
    void *f104;
    int f108;
    char pad10c[0x114 - 0x10c];
    unsigned int flags;
} Core;

extern Core gCartridgeState;

void CARDi_SetTask(int task) {
    Core *const c = &gCartridgeState;
    OS_SetThreadPriority(c->thread, c->f108);
    c->f104 = c->thread;
    c->f40 = task;
    c->flags |= 8;
    OS_WakeupThreadDirect(c->thread);
}
