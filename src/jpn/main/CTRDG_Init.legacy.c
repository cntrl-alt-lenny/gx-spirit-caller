#include <nitro/pxi.h>

extern int data_021a9864, data_021a9868;
extern int (*data_021a986c)(int);
extern unsigned char data_021a9940[];
extern void func_020a6008(void), func_020a6138(void);
extern int PXI_IsCallbackReady(int tag, int processor);
extern void PXI_SetFifoRecvCallback(int slot, int value);
extern void CTRDGi_CallbackForInitModuleInfo(int, int);
extern void CTRDGi_PulledOutCallback(int, int value);
extern void CTRDGi_CallbackForSetPhi(void);
extern void CTRDGi_InitTaskThread(void *self);
extern void CTRDG_Enable(int);

void CTRDG_Init(void) {
    if (data_021a9864) {
        return;
    }
    data_021a9864 = 1;
    func_020a6008();
    data_021a9868 = 0;
    PXI_Init();
    while (PXI_IsCallbackReady(13, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(13, (int)CTRDGi_CallbackForInitModuleInfo);
    func_020a6138();
    PXI_SetFifoRecvCallback(13, 0);
    PXI_SetFifoRecvCallback(13, (int)CTRDGi_PulledOutCallback);
    data_021a986c = 0;
    CTRDGi_InitTaskThread(data_021a9940);
    PXI_SetFifoRecvCallback(17, (int)CTRDGi_CallbackForSetPhi);
    CTRDG_Enable(0);
}
