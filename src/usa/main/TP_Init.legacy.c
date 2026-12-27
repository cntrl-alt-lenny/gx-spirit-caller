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

extern unsigned short data_021a82b0;
extern State data_021a82b4;
extern void PXI_SetFifoRecvCallback(int slot, void *value);
extern void TPi_TpCallback(int unused, unsigned int value, int error);

void TP_Init(void) {
    if (data_021a82b0 != 0) {
        return;
    }
    data_021a82b0 = 1;
    PXI_Init();
    data_021a82b4.f32 = 0;
    data_021a82b4.f36 = 0;
    data_021a82b4.fc = 0;
    data_021a82b4.f0 = 0;
    data_021a82b4.f10 = 0;
    data_021a82b4.f30 = 0;
    data_021a82b4.f34 = 0;
    while (PXI_IsCallbackReady(6, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(6, TPi_TpCallback);
}
