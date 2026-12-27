#include <nitro/os_irq.h>

typedef struct {
    char            _pad[0x64];
    unsigned int    flag;        /* +0x64 */
} ctx_020919d8_t;

extern void OSi_RescheduleThread(void);

void OS_WakeupThreadDirect(ctx_020919d8_t *thread) {
    int saved = OS_DisableIrq();
    thread->flag = 1;
    OSi_RescheduleThread();
    OS_RestoreIrq(saved);
}
