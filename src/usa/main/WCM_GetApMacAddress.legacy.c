#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include "../game/library_objects.h"

/* The MAC address of the access point we are connected to. NULL without a connection, or while the
 * library is being reset. */
unsigned char *WCM_GetApMacAddress(void) {
    WcmWork *work;
    unsigned char *mac = 0;
    int irq;

    work = WCMi_GetSystemWork();
    irq = OS_DisableIrq();
    if (work != 0 && work->phase == WCM_PHASE_CONNECTED) {
        if (work->resetting == 0) {
            mac = work->bss.bssid;
        }
    }
    OS_RestoreIrq(irq);
    return mac;
}
