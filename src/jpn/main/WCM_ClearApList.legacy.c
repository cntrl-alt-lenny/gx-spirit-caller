/* WCM_ClearApList: with interrupts off, clear the table at gWcmWork +
 * 0x2270 (size at +0x2274) when present. */
#include "../game/wireless_scan.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/wcm.h>

#include "../game/library_objects.h"

void WCM_ClearApList(void) {
    int irq;
    WcmWork *work;

    irq = OS_DisableIrq();
    work = WCMi_GetSystemWork();
    if (work == 0) {
        OS_RestoreIrq(irq);
        return;
    }
    if (work->apList != 0 && (int)work->apListSize > 0) {
        MI_CpuFill8(work->apList, 0, work->apListSize);
    }
    OS_RestoreIrq(irq);
}
