#include <nitro/pxi.h>
#include <nitro/swi.h>

#define PXI_TAG_NVRAM 4

extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern int DwcBackup_RunFifoTransaction(unsigned int state, unsigned int address,
                                        unsigned int size, unsigned int buffer);
extern void Callback_NVRAM(int tag, unsigned int data, int error);

/* Runs state 7 of DwcBackup_RunFifoTransaction (FIFO word 0x03002100 on tag 4) until it succeeds,
 * after writing. Returns 1. */
int DwcBackup_FinishWrite(void) {
    while (PXI_IsCallbackReady(PXI_TAG_NVRAM, 1) == 0) {
    }

    PXI_SetFifoRecvCallback(PXI_TAG_NVRAM, Callback_NVRAM);

    for (;;) {
        if (DwcBackup_RunFifoTransaction(7, 0, 0, 0) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }

    return 1;
}
