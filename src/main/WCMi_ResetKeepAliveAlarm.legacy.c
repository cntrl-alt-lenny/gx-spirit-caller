#include <nitro/os_irq.h>

extern void *data_021a088c;
extern void func_020933bc(void *p);
extern int OS_SetAlarm(void *a, int b, int c, void *d, int e);
extern void WcmKeepAliveAlarm(void);

void WCMi_ResetKeepAliveAlarm(void) {
    int saved = OS_DisableIrq();
    func_020933bc((char *)data_021a088c + 0x22cc);
    if (*(int *)((char *)data_021a088c + 0x2000 + 0x260) == 9) {
        OS_SetAlarm((char *)data_021a088c + 0x22cc, 0x022f5341, 0, (void *)WcmKeepAliveAlarm, 0);
    }
    OS_RestoreIrq(saved);
}
