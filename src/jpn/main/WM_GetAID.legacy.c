#include <nitro/os_irq.h>

#include "../game/wireless_library.h"

int WM_GetAID(void) {
    int saved = OS_DisableIrq();
    WmWork *work = gWmSystemWork;
    int aid = work ? work->aid : 0;
    OS_RestoreIrq(saved);
    return aid;
}
