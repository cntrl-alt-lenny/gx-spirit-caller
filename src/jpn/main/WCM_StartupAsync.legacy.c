#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include <nitro/wm_state.h>

typedef unsigned int u32;
typedef struct {
    char pad0[0x2260];
    int state;
    char pad1[8];
    u32 mode;
    char pad2[0x10];
    unsigned short status;
} State;
typedef struct {
    char pad[2];
    unsigned short field_2, field_4, field_6;
} func_0207ae74_t;
extern State *data_021a07ac;
/* The IRQ assembly primitive returns the old mask in r0. */
extern void WcmConfigure(u32 *p, int arg);
extern int WM_Init(int a0, int a1);
extern int WM_SetIndCallback(void *arg);
extern int WM_Enable(int a0);
extern void WcmWmcbIndication(func_0207ae74_t *self);
extern void WcmWmcbCommon(void *arg);

int WCM_StartupAsync(u32 *p, int arg) {
    int mask = OS_DisableIrq();
    State *s = data_021a07ac;
    if (s == 0) {
        OS_RestoreIrq(mask);
        return 1;
    }
    switch (s->state) {
    case 1:
        WcmConfigure(p, arg);
        break;
    case 2:
        OS_RestoreIrq(mask);
        return 2;
    case 3:
        OS_RestoreIrq(mask);
        return 0;
    default:
        OS_RestoreIrq(mask);
        return 1;
    }
    switch (WM_Init((int)data_021a07ac, (unsigned short)data_021a07ac->mode)) {
    case 3:
        WcmSetPhase(11);
        OS_RestoreIrq(mask);
        return 7;
    case 4:
        OS_RestoreIrq(mask);
        return 5;
    case 1:
    case 2:
    case 5:
    case 6:
    default:
        WcmSetPhase(11);
        OS_RestoreIrq(mask);
        return 7;
    case 0:
        break;
    }
    if (WM_GetAllowedChannel() == 0) {
        if (WM_Finish() != 0) {
            WcmSetPhase(11);
            OS_RestoreIrq(mask);
            return 7;
        }
        OS_RestoreIrq(mask);
        return 5;
    }
    if (WM_SetIndCallback((void *)WcmWmcbIndication) != 0) {
        WcmSetPhase(11);
        OS_RestoreIrq(mask);
        return 7;
    }
    switch (WM_Enable((int)WcmWmcbCommon)) {
    case 2:
        WcmSetPhase(2);
        data_021a07ac->status = 1;
        break;
    case 8:
        WcmSetPhase(12);
        OS_RestoreIrq(mask);
        return 1;
    case 3:
    default:
        WcmSetPhase(11);
        OS_RestoreIrq(mask);
        return 7;
    }
    OS_RestoreIrq(mask);
    return 3;
}


