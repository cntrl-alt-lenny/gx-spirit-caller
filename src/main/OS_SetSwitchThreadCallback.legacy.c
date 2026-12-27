#include <nitro/os_irq.h>

typedef struct {
    char _pad[0xc];
    int  f_c;
} state_021a63d0_t;

extern state_021a63d0_t gOsThreadInfo;

int OS_SetSwitchThreadCallback(int arg) {
    int saved = OS_DisableIrq();
    int old = gOsThreadInfo.f_c;
    gOsThreadInfo.f_c = arg;
    OS_RestoreIrq(saved);
    return old;
}
