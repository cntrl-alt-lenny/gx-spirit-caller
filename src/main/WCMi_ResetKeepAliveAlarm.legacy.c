#include <nitro/os_irq.h>

extern void *gWcmWork;
extern void func_020933bc(void *p);
extern void OS_SetAlarm(void *alarm, unsigned long long delay, void *handler, void *arg);
extern void WcmKeepAliveAlarm(int x);

void WCMi_ResetKeepAliveAlarm(void) {
    int saved = OS_DisableIrq();
    func_020933bc((char *)gWcmWork + 0x22cc);
    if (*(int *)((char *)gWcmWork + 0x2000 + 0x260) == 9) {
        OS_SetAlarm((char *)gWcmWork + 0x22cc, 0x022f5341, (void *)WcmKeepAliveAlarm, 0);
    }
    OS_RestoreIrq(saved);
}
