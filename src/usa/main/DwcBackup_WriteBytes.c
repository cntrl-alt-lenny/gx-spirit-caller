#include <nitro/os_cache.h>
#include <nitro/pxi.h>
#include <nitro/swi.h>

#define PXI_TAG_NVRAM 4
#define BACKUP_START_WRITE 2

extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern int DwcBackup_RunFifoTransaction(unsigned int state, unsigned int address,
                                        unsigned int size, unsigned int buffer);
extern void Callback_NVRAM(int tag, unsigned int data, int error);

/* Writes length bytes of source to the backup memory at destination, retrying until it works. */
void DwcBackup_WriteBytes(unsigned int destination, unsigned int length, void *source) {
    while (PXI_IsCallbackReady(PXI_TAG_NVRAM, 1) == 0) {
    }

    PXI_SetFifoRecvCallback(PXI_TAG_NVRAM, Callback_NVRAM);
    DC_StoreRange(source, length);

    for (;;) {
        if (DwcBackup_RunFifoTransaction(BACKUP_START_WRITE, destination, length,
                                         (unsigned int)source) == 1) {
            return;
        }
        WaitByLoop(0x40000);
    }
}
