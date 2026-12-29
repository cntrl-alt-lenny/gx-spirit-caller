/* Keep the message volatile because another thread can change it. */
#include "../game/cartridge_tasks.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

void CTRDGi_TaskThread(void *arg) {
    CartridgeTaskThread *ctx = arg;
    CartridgeTask m;
    int irq;

    for (;;) {
        MI_CpuFill8(&m, 0, 0x24);
        irq = OS_DisableIrq();
        while (ctx->task == 0) {
            OS_SleepThread(0);
        }
        m = *ctx->task;
        OS_RestoreIrq(irq);
        if (m.run != 0) {
            m.result = m.run(&m);
        }
        irq = OS_DisableIrq();
        gCtrdgTaskInfo.unk22 = 0;
        if (m.done != 0) {
            m.done(&m);
        }
        if (gCtrdgTaskThread == 0) {
            break;
        }
        ctx->task = 0;
        OS_RestoreIrq(irq);
    }
    OS_ExitThread();
}
