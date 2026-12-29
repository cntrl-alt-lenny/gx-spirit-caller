#include "../game/wireless_scan.h"

extern void WCMi_CpsifSendNullPacket(void);

void WcmKeepAliveAlarm(void *unused) {
    WCMi_CpsifSendNullPacket();
    WCMi_ResetKeepAliveAlarm();
}
