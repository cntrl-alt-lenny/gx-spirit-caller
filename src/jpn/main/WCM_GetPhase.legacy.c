#include "../game/wcm_state.h"
#include <nitro/os_irq.h>

#include "../game/library_objects.h"

int WCM_GetPhase(void) {
    int saved = OS_DisableIrq();
    int phase = 0;
    WcmWork *work = gWcmWork;
    if (work) {
        phase = work->phase;
    }
    OS_RestoreIrq(saved);
    return phase;
}
