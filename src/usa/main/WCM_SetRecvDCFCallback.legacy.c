#include "../game/wcm_state.h"
#include <nitro/os_irq.h>

#include "../game/library_objects.h"

void WCM_SetRecvDCFCallback(void (*callback)(void *, void *, unsigned char *, unsigned int)) {
    int saved = OS_DisableIrq();
    gWcmCpsifWork.recvCallback = callback;
    OS_RestoreIrq(saved);
}
