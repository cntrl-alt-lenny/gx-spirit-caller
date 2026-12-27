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

extern State data_021a0890;
extern char data_021a0894[], data_021a089c[];
extern void WcmCpsifWmCallback(evt_c9f0_t *e);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int WM_SetDCFData(void (*callback)(evt_c9f0_t *), const void *address, void *data,
    unsigned int size);

int WCM_SendDCFData(const void *address, const void *src, int size) {
    int irq;
    unsigned char *b;

    irq = OS_DisableIrq();
    if (WCMi_GetSystemWork() == 0) {
        OS_RestoreIrq(irq);
        return -1;
    }
    OS_LockMutex(data_021a089c);
    b = WCMi_GetSystemWork();
    if (b == 0) {
        OS_UnlockMutex(data_021a089c);
        OS_RestoreIrq(irq);
        return -1;
    }
    if (*(int *)(b + 0x2260) != 9 || b[0x226b] == 1) {
        OS_UnlockMutex(data_021a089c);
        OS_RestoreIrq(irq);
        return -4;
    }
    func_02094688(src, b + 0xf00, size);
    switch (WM_SetDCFData(WcmCpsifWmCallback, address, b + 0xf00, (unsigned short)size)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    default:
        OS_UnlockMutex(data_021a089c);
        OS_RestoreIrq(irq);
        return -5;
    case 2:
        break;
    }
    OS_SleepThread(data_021a0894);
    switch (data_021a0890.f24) {
    case 0:
        break;
    case 1:
    default:
        OS_UnlockMutex(data_021a089c);
        OS_RestoreIrq(irq);
        return -5;
    }
    OS_UnlockMutex(data_021a089c);
    OS_RestoreIrq(irq);
    return size;
}
