#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/wcm.h>

typedef struct {
    unsigned short type, val;
} evt_c9f0_t;

typedef struct {
    char pad[0x24];
    int f24;
} State;

extern State gWcmCpsifWork;
extern char gWCM_SendDcfThreadQueue[], gWcmCpsifMutex[];
extern void WcmCpsifWmCallback(evt_c9f0_t *e);
extern void func_02094688(const void *src, void *dst, unsigned int size);
typedef union WmEvent WmEvent; /* evt_c9f0_t is the start of one */
typedef void (*WmCallback)(WmEvent *event);
extern int WM_SetDCFData(WmCallback callback, const void *mac, void *data, unsigned int size);

int WCM_SendDCFData(const void *address, const void *src, int size) {
    int irq;
    unsigned char *b;

    irq = OS_DisableIrq();
    if (WCMi_GetSystemWork() == 0) {
        OS_RestoreIrq(irq);
        return -1;
    }
    OS_LockMutex(gWcmCpsifMutex);
    b = WCMi_GetSystemWork();
    if (b == 0) {
        OS_UnlockMutex(gWcmCpsifMutex);
        OS_RestoreIrq(irq);
        return -1;
    }
    if (*(int *)(b + 0x2260) != 9 || b[0x226b] == 1) {
        OS_UnlockMutex(gWcmCpsifMutex);
        OS_RestoreIrq(irq);
        return -4;
    }
    func_02094688(src, b + 0xf00, size);
    switch (WM_SetDCFData((WmCallback)WcmCpsifWmCallback, address, b + 0xf00,
        (unsigned short)size)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        OS_UnlockMutex(gWcmCpsifMutex);
        OS_RestoreIrq(irq);
        return -5;
    case 2:
        break;
    }
    OS_SleepThread(gWCM_SendDcfThreadQueue);
    switch (gWcmCpsifWork.f24) {
    case 0:
        break;
    case 1:
    default:
        OS_UnlockMutex(gWcmCpsifMutex);
        OS_RestoreIrq(irq);
        return -5;
    }
    OS_UnlockMutex(gWcmCpsifMutex);
    OS_RestoreIrq(irq);
    return size;
}
