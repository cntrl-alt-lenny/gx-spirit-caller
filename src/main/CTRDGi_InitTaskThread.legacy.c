/* CTRDGi_InitTaskThread: IRQ-bracketed one-shot init. If data_021a9b08 is
 * unset, claim it as self, arm two sub-buffers via CTRDGi_InitTaskInfo,
 * clear self->0xc0, register self via OS_CreateThread, then notify via
 * OS_WakeupThreadDirect.
 */

#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void CTRDGi_InitTaskInfo(void *task);
extern void CTRDGi_TaskThread(void *ctx);
extern void *data_021a9b08;
extern char data_021a9b0c[];
extern char data_021a9f30[];

void CTRDGi_InitTaskThread(void *self) {
    int saved = OS_DisableIrq();

    if (data_021a9b08 == 0) {
        data_021a9b08 = self;
        CTRDGi_InitTaskInfo((char *)self + 0xc4);
        CTRDGi_InitTaskInfo(data_021a9b0c);
        *(int *)((char *)self + 0xc0) = 0;
        OS_CreateThread(self, CTRDGi_TaskThread, self, data_021a9f30, 0x400, 0x14);
        OS_WakeupThreadDirect(self);
    }
    OS_RestoreIrq(saved);
}
