/* CTRDGi_InitTaskThread: starts the thread for the cartridge slot, once. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>

#define TASK_INFO_SIZE 0x24     /* CTRDGi_InitTaskInfo clears so much */

typedef struct {
    OSThread thread;
    void *task;                 /* 0xc0: the next one to run, or 0 */
    char lastTask[TASK_INFO_SIZE]; /* 0xc4 (guess) */
} TaskThread;                   /* 0xe8 bytes: gCtrdgTaskThreadMemory */

extern TaskThread *gCtrdgTaskThread;       /* 0 until the thread exists */
extern char gCtrdgTaskInfo[];            /* a task; the thread's stack comes after it */
extern char gExitState[];            /* the end of that stack */
extern void CTRDGi_InitTaskInfo(void *task);
extern void CTRDGi_TaskThread(void *arg);

void CTRDGi_InitTaskThread(void *memory) {
    TaskThread *self = memory;
    int saved = OS_DisableIrq();

    if (gCtrdgTaskThread == 0) {
        gCtrdgTaskThread = self;
        CTRDGi_InitTaskInfo(self->lastTask);
        CTRDGi_InitTaskInfo(gCtrdgTaskInfo);
        self->task = 0;
        OS_CreateThread(&self->thread, CTRDGi_TaskThread, self, gExitState, 0x400, 20);
        OS_WakeupThreadDirect(&self->thread);
    }
    OS_RestoreIrq(saved);
}
