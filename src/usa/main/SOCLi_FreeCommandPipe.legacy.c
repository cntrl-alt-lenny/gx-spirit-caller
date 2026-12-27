/* SOCLi_FreeCommandPipe: early-out if a0==0. Otherwise re-init a0+0x20, disable
 * IRQ, walk the a0 list via OS_ReceiveMessage's out-param, firing
 * OS_SendMessage/SOCLi_FreeCommandPacket per node with a field_8 payload, then
 * restore IRQ. */
#include <nitro/os_irq.h>

extern void OS_JoinThread(void *self);
extern unsigned int OS_DisableScheduler(void);
extern int OS_ReceiveMessage(void *a0, void **out, int flags);
extern int OS_SendMessage(int a, int message, int flags);
extern void SOCLi_FreeCommandPacket(void *packet);
extern unsigned int OS_EnableScheduler(void);
extern void OS_RescheduleThread(void);

void SOCLi_FreeCommandPipe(void *pipe) {
    int saved;
    void *node;

    if (pipe == 0) {
        return;
    }
    OS_JoinThread((char *)pipe + 0x20);
    saved = OS_DisableIrq();
    OS_DisableScheduler();
    if (OS_ReceiveMessage(pipe, &node, 0) != 0) {
        do {
            if (node != 0) {
                int f8 = *(int *)((char *)node + 8);
                if (f8 != 0) {
                    OS_SendMessage(f8, -11, 0);
                }
                SOCLi_FreeCommandPacket(node);
            }
        } while (OS_ReceiveMessage(pipe, &node, 0) != 0);
    }
    OS_EnableScheduler();
    OS_RescheduleThread();
    OS_RestoreIrq(saved);
}
