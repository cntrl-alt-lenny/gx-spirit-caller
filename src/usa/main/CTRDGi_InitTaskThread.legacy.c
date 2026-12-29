/* CTRDGi_InitTaskThread: starts the thread for the cartridge slot, once. */
#include "../game/exit_callbacks.h"
#include "../game/cartridge_tasks.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

extern void CTRDGi_InitTaskInfo(void *task);
extern void CTRDGi_TaskThread(void *arg);

void CTRDGi_InitTaskThread(void *memory) {
    CartridgeTaskThread *self = memory;
    int saved = OS_DisableIrq();

    if (gCtrdgTaskThread == 0) {
        gCtrdgTaskThread = self;
        CTRDGi_InitTaskInfo(&self->lastTask);
        CTRDGi_InitTaskInfo(&gCtrdgTaskInfo);
        self->task = 0;
        OS_CreateThread(&self->thread, CTRDGi_TaskThread, self, gExitState, 0x400, 20);
        OS_WakeupThreadDirect(&self->thread);
    }
    OS_RestoreIrq(saved);
}
