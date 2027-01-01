#include "game/cartridge_state.h"
#include "game/cartridge_slot.h"
#include "game/pxi_callbacks.h"
#include <nitro/pxi.h>

extern void CTRDGi_CallbackForInitModuleInfo(int, int);
extern void CTRDGi_InitTaskThread(void *self);

void CTRDG_Init(void) {
    if (gCtrdgInitialized) {
        return;
    }
    gCtrdgInitialized = 1;
    Cartridge_InitLock();
    gCtrdgPulledOut = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(PXI_TAG_CARTRIDGE, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(PXI_TAG_CARTRIDGE,
        (void (*)(int, unsigned int, int))CTRDGi_CallbackForInitModuleInfo);
    Cartridge_InitSharedInfo();
    PXI_SetFifoRecvCallback(PXI_TAG_CARTRIDGE, 0);
    PXI_SetFifoRecvCallback(PXI_TAG_CARTRIDGE,
        (void (*)(int, unsigned int, int))CTRDGi_PulledOutCallback);
    gCtrdgPulledOutCallback = 0;
    CTRDGi_InitTaskThread(&gCtrdgTaskThreadMemory);
    PXI_SetFifoRecvCallback(PXI_TAG_CARTRIDGE_PHI,
        (void (*)(int, unsigned int, int))CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(0);
}
