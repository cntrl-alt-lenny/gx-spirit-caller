#include <nitro/os_irq.h>
#include <nitro/wcm.h>
#include "../game/library_objects.h"

/* The name of the network we are connected to, with its length in *length (which may be NULL).
 * NULL and length 0 without a connection, or while the library is being reset. */
unsigned char *WCM_GetApEssid(unsigned short *length) {
    WcmWork *work;
    unsigned char *ssid = 0;
    unsigned short ssidLength = 0;
    int irq;

    work = WCMi_GetSystemWork();
    irq = OS_DisableIrq();
    if (work != 0 && work->phase == WCM_PHASE_CONNECTED) {
        if (work->resetting == 0) {
            ssid = work->bss.ssid;
            ssidLength = work->bss.ssidLength;
        }
    }
    OS_RestoreIrq(irq);
    if (length != 0) {
        *length = ssidLength;
    }
    return ssid;
}
