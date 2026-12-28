#include <nitro/pxi.h>

typedef struct {
    int f0;
    char pad4[8];
    unsigned short fc;
    char pad_e[2];
    int f10;
    char pad14[0x30 - 0x14];
    unsigned short f30;
    unsigned short f32;
    unsigned short f34;
    unsigned short f36;
} State;

extern unsigned short gTpInitialized;
extern State gTpWork;
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void TPi_TpCallback(int unused, unsigned int value, int error);

void TP_Init(void) {
    if (gTpInitialized != 0) {
        return;
    }
    gTpInitialized = 1;
    PXI_Init();
    gTpWork.f32 = 0;
    gTpWork.f36 = 0;
    gTpWork.fc = 0;
    gTpWork.f0 = 0;
    gTpWork.f10 = 0;
    gTpWork.f30 = 0;
    gTpWork.f34 = 0;
    while (PXI_IsCallbackReady(6, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(6, TPi_TpCallback);
}
