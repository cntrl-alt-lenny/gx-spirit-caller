#include <nitro/os_sync.h>
#include <nitro/pxi.h>

typedef struct {
    int f_0;
    int f_4;
    int f_8;
    int f_c;
} state_021_4clear_t;

typedef struct {
    unsigned short ready;
    unsigned short *out;
} Result;

extern unsigned short data_021a82ec;
extern int data_021a8304[4];
extern Result data_021a832c[5];
extern state_021_4clear_t data_021a8314;
extern int data_021a82fc;
extern void PXI_SetFifoRecvCallback(int slot, int value);
extern void PMi_CommonCallback(int, int word, int error);

void PM_Init(void) {
    int i;

    if (data_021a82ec != 0) {
        return;
    }
    data_021a82ec = 1;
    data_021a8304[0] = 0;
    data_021a8304[1] = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, (int)PMi_CommonCallback);
    for (i = 0; i < 5; i++) {
        data_021a832c[i].ready = 0;
    }
    OS_InitMutex(&data_021a8314);
    data_021a82fc = *(int *)0x027ffc3c;
}
