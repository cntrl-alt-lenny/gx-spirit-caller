#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>

typedef unsigned int u32;
typedef struct {
    int *buffer;
    int command;
    char pad[0x10c];
    volatile u32 flags;
} Context;

int CARDi_Request(Context *p, int command, int count) {
    int saved;
    int result;

    if (!(p->flags & 2)) {
        p->flags |= 2;
        while (!PXI_IsCallbackReady(11, 1)) {
            OS_SpinWait(100);
        }
        CARDi_Request(p, 0, 1);
    }
    DC_FlushRange(p->buffer, 0x60);
    DC_WaitWriteBufferEmpty();
    do {
        p->command = command;
        p->flags |= 0x20;
        while (PXI_SendWordByFifo(11, command, 1) < 0) {}
        if (command == 0) {
            int buffer = (int)p->buffer;
            while (PXI_SendWordByFifo(11, buffer, 1) < 0) {}
        }
        saved = OS_DisableIrq();
        while (p->flags & 0x20) {
            OS_SleepThread(0);
        }
        OS_RestoreIrq(saved);
        DC_InvalidateRange(p->buffer, 0x60);
        result = *p->buffer;
    } while (result == 4 && --count > 0);
    return result == 0;
}
