#include <nitro/pxi.h>

extern int gCtrdgInitialized, gCtrdgPulledOut;
extern int (*gCtrdgPulledOutCallback)(int);
extern unsigned char gCtrdgTaskThreadMemory[];
extern void Cartridge_InitLock(void), Cartridge_InitSharedInfo(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void CTRDGi_CallbackForInitModuleInfo(int, int);
extern void CTRDGi_PulledOutCallback(int, int value);
extern void CTRDGi_CallbackForSetPhi(void);
extern void CTRDGi_InitTaskThread(void *self);
extern void CTRDG_Enable(int);

void CTRDG_Init(void) {
    if (gCtrdgInitialized) {
        return;
    }
    gCtrdgInitialized = 1;
    Cartridge_InitLock();
    gCtrdgPulledOut = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(13, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(13, (void (*)(int, unsigned int, int))CTRDGi_CallbackForInitModuleInfo);
    Cartridge_InitSharedInfo();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, (void (*)(int, unsigned int, int))CTRDGi_PulledOutCallback);
    gCtrdgPulledOutCallback = 0;
    CTRDGi_InitTaskThread(gCtrdgTaskThreadMemory);
    PXI_SetFifoRecvCallback(17, (void (*)(int, unsigned int, int))CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(0);
}
