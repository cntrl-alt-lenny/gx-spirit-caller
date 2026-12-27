#include <nitro/os_irq.h>
#include <nitro/wcm.h>

extern int WM_PowerOff(int callback);
extern void WcmWmcbCommon(void *self);
extern void *gWcmWork;

int WCM_CleanupAsync(void) {
    int irq = OS_DisableIrq();
    if (gWcmWork == 0) {
        OS_RestoreIrq(irq);
        return 1;
    }
    switch (*(int *)((char *)gWcmWork + 0x2260)) {
    case 4:
        OS_RestoreIrq(irq);
        return 2;
    case 1:
        OS_RestoreIrq(irq);
        return 0;
    default:
        OS_RestoreIrq(irq);
        return 1;
    case 3:
        switch (WM_PowerOff((int)WcmWmcbCommon)) {
        case 2:
            WcmSetPhase(4);
            *(unsigned short *)((char *)gWcmWork + 0x2280) = 2;
            break;
        case 8:
            OS_RestoreIrq(irq);
            return 4;
        case 3:
        default:
            WcmSetPhase(0xb);
            OS_RestoreIrq(irq);
            return 7;
        }
        OS_RestoreIrq(irq);
        return 3;
    }
}
