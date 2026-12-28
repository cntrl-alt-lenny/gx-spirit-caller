#include <nitro/os_irq.h>

typedef struct {
    char _pad[0x28];
    int  f_28;
} state_021a0890_t;

extern state_021a0890_t gWcmCpsifWork;

void WCM_SetRecvDCFCallback(int callback) {
    int saved = OS_DisableIrq();
    gWcmCpsifWork.f_28 = callback;
    OS_RestoreIrq(saved);
}
