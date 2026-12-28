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

extern unsigned short gPmInitialised;
extern int gPmiWork[4];
extern Result gPMi_RegisterReadRequests[5];
extern state_021_4clear_t gPmiMutex;
extern int gPmLcdOffFrame;
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void PMi_CommonCallback(int unused, unsigned int word, int error);

void PM_Init(void) {
    int i;

    if (gPmInitialised != 0) {
        return;
    }
    gPmInitialised = 1;
    gPmiWork[0] = 0;
    gPmiWork[1] = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, PMi_CommonCallback);
    for (i = 0; i < 5; i++) {
        gPMi_RegisterReadRequests[i].ready = 0;
    }
    OS_InitMutex(&gPmiMutex);
    gPmLcdOffFrame = *(int *)0x027ffc3c;
}
