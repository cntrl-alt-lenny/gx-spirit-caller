#include <nitro/os_sync.h>

#include "../game/wireless_library.h"

typedef struct {
    char _pad[0x24];
    int f24; /* +0x24 */
} data_021a0890_t;

extern data_021a0890_t gWcmCpsifWork;
extern char gWCM_SendDcfThreadQueue[];
extern void WCMi_ResetKeepAliveAlarm(void);

void WcmCpsifWmCallback(union WmEvent *e) {
    if (e->head.command != 0x12) {
        return;
    }
    gWcmCpsifWork.f24 = e->head.error;
    if (e->head.error == 0) {
        WCMi_ResetKeepAliveAlarm();
    }
    OS_WakeupThread(gWCM_SendDcfThreadQueue);
}
