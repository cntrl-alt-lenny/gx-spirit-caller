#include <nitro/wcm.h>

extern int WcmCpsifTryLockMutexInIRQ(void *a0);
extern int WM_SetDCFData(void *a0, void *a1, void *a2, int a3);
extern void WcmCpsifUnlockMutexInIRQ(void *a0);
extern void WcmCpsifKACallback(void);
extern char data_021a07bc[];

void WCMi_CpsifSendNullPacket(void) {
    char *p = WCMi_GetSystemWork();

    if (p == 0) {
        return;
    }
    if (*(int *)(p + 0x2260) != 9) {
        return;
    }
    if (*(unsigned char *)(p + 0x226b) == 1) {
        return;
    }
    if (WcmCpsifTryLockMutexInIRQ(data_021a07bc) == 0) {
        return;
    }
    if (WM_SetDCFData((void *)WcmCpsifKACallback, p + 0x2144, p + 0xf00, 0) == 2) {
        return;
    }
    WcmCpsifUnlockMutexInIRQ(data_021a07bc);
}
