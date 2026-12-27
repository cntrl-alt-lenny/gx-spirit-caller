#include <nitro/os_irq.h>

typedef struct {
    char _pad[0x28];
    int  f_28;
} state_021a0890_t;

extern state_021a0890_t data_021a07b0;

void WCM_SetRecvDCFCallback(int callback) {
    int saved = OS_DisableIrq();
    data_021a07b0.f_28 = callback;
    OS_RestoreIrq(saved);
}
