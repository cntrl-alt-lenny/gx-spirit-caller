#include <nitro/os_sync.h>

typedef struct {
    char _pad_00[0x12];
    unsigned short field_12;
    char _pad_14[0x1c];
    int field_30;
    char _pad_34[0x1c];
    void *field_50;
} data_0219b2e0_t;

extern data_0219b2e0_t data_0219b2e0;
extern int data_0219b36c;
extern int data_0219b384;
extern int data_0219b490;
extern int data_0219d088;

extern void func_02036590(void *addr, int val);
extern void func_020378c8(int a, int b);
extern void NNS_SndStopSoundAll(void);
extern void func_020379ec(void);
extern void func_020379c4(int);
extern void func_02088e6c(void);
extern int func_02088d7c(void);
extern void func_02088d8c(void);
extern void NNS_SndHeapDestroy(void *);
extern void OS_DestroyThread(void *);
extern void func_0207d4d0(void *);

void func_02034b2c(void) {
    func_02036590((void *)0x08f00004, 0);
    func_020378c8(-1, 0);
    NNS_SndStopSoundAll();
    func_020379ec();
    func_020379c4(0);
    func_02088e6c();
    OS_LockMutex(&data_0219b36c);
    OS_DestroyThread(&data_0219d088);
    OS_UnlockMutex(&data_0219b36c);
    OS_LockMutex(&data_0219b384);
    OS_DestroyThread(&data_0219b490);
    OS_UnlockMutex(&data_0219b384);
    while (func_02088d7c() != 0) {
    }
    func_02088d8c();
    data_0219b2e0.field_12 = 0;
    func_0207d4d0(data_0219b2e0.field_50);
    NNS_SndHeapDestroy((void *)data_0219b2e0.field_30);
}
