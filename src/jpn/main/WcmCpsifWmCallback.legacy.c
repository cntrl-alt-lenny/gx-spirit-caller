#include <nitro/os_sync.h>

typedef struct {
    unsigned short type; /* +0x0 */
    unsigned short val; /* +0x2 */
} evt_c9f0_t;

typedef struct {
    char _pad[0x24];
    int f24; /* +0x24 */
} data_021a0890_t;

extern data_021a0890_t gWcmCpsifWork;
extern char gWCM_SendDcfThreadQueue[];
extern void WCMi_ResetKeepAliveAlarm(void);

void WcmCpsifWmCallback(evt_c9f0_t *e) {
    if (e->type != 0x12) {
        return;
    }
    gWcmCpsifWork.f24 = e->val;
    if (e->val == 0) {
        WCMi_ResetKeepAliveAlarm();
    }
    OS_WakeupThread(gWCM_SendDcfThreadQueue);
}
