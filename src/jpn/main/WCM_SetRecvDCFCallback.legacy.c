#include <nitro/os_irq.h>

typedef struct {
    char _pad[0x28];
    void (*recvCallback)(void *, void *, unsigned char *, unsigned int);
} state_021a0890_t;

extern state_021a0890_t gWcmCpsifWork;

void WCM_SetRecvDCFCallback(void (*callback)(void *, void *, unsigned char *, unsigned int)) {
    int saved = OS_DisableIrq();
    gWcmCpsifWork.recvCallback = callback;
    OS_RestoreIrq(saved);
}
