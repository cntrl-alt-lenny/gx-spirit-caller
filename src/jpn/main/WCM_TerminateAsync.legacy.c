#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include <nitro/wm_state.h>

extern int WMi_GetStatusAddress(void);
extern int WM_Disable(int a0);
extern int WM_PowerOff(int a0);
typedef struct Callback Callback;
extern int WM_Reset(void (*callback)(Callback *));
extern void WcmWmcbCommon(void *event);
extern int WcmWcmbReset(void *event);
extern unsigned char *data_021a07ac;

int WCM_TerminateAsync(void) {
    int irq = OS_DisableIrq();
    unsigned short *p;
    int result;
    if (data_021a07ac == 0) {
        OS_RestoreIrq(irq);
        return 1;
    }
    switch (*(unsigned int *)(data_021a07ac + 0x2260)) {
    case 13:
        OS_RestoreIrq(irq);
        return 2;
    case 1:
        OS_RestoreIrq(irq);
        return 0;
    case 6:
        WcmSetPhase(13);
        *(unsigned short *)(data_021a07ac + 0x2280) = 9;
        OS_RestoreIrq(irq);
        return 3;
    default:
        OS_RestoreIrq(irq);
        return 1;
    case 3:
    case 9:
    case 12:
        break;
    }
    if (data_021a07ac[0x226b] == 1) {
        WcmSetPhase(13);
        *(unsigned short *)(data_021a07ac + 0x2280) = 9;
    } else {
        p = (unsigned short *)WMi_GetStatusAddress();
        DC_InvalidateRange(p, 2);
        switch (*p) {
        case 0:
            result = WM_Finish();
            if (result == 0) {
                WcmSetPhase(1);
                *(unsigned short *)(data_021a07ac + 0x2280) = 0;
                OS_RestoreIrq(irq);
                return 0;
            }
            break;
        case 1:
            result = WM_Disable((int)WcmWmcbCommon);
            break;
        case 2:
            result = WM_PowerOff((int)WcmWmcbCommon);
            break;
        default:
            data_021a07ac[0x226b] = 1;
            result = WM_Reset((void (*)(Callback *))WcmWcmbReset);
            break;
        }
        switch (result) {
        case 2:
            WcmSetPhase(13);
            *(unsigned short *)(data_021a07ac + 0x2280) = 9;
            break;
        case 8:
            OS_RestoreIrq(irq);
            return 4;
        case 3:
        default:
            WcmSetPhase(11);
            OS_RestoreIrq(irq);
            return 7;
        }
    }
    OS_RestoreIrq(irq);
    return 3;
}
