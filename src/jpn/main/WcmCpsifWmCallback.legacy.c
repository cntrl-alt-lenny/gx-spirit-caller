#include "../game/wireless_scan.h"
#include <nitro/os_sync.h>

#include "../game/wireless_library.h"

#include "../game/library_objects.h"

extern WcmCpsifWork gWcmCpsifWork;
extern char gWCM_SendDcfThreadQueue[];

void WcmCpsifWmCallback(union WmEvent *event) {
    if (event->head.command != WM_COMMAND_SET_DCF_DATA) {
        return;
    }
    gWcmCpsifWork.sendResult = event->head.error;
    if (event->head.error == 0) {
        WCMi_ResetKeepAliveAlarm();
    }
    OS_WakeupThread(gWCM_SendDcfThreadQueue);
}
