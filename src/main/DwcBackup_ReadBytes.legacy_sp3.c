#include <nitro/os_cache.h>
#include <nitro/pxi.h>
#include <nitro/swi.h>

#define PXI_TAG_NVRAM 4
#define BACKUP_START_READ 1

extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
/* size is declared short here, unlike in the definition: the original narrows it before the call.
 * Nothing is lost that is sent: state 1 sends only the low 16 bits. */
extern int DwcBackup_RunFifoTransaction(unsigned int state, unsigned int address,
                                        unsigned short size, unsigned int buffer);
extern void Callback_NVRAM(int tag, unsigned int data, int error);

/* Reads size bytes (below 0x10000) of the backup memory at source into dst, retrying until it
 * works. Returns 1. */
int DwcBackup_ReadBytes(unsigned int source, unsigned int size, void *dst) {
    DC_InvalidateRange(dst, size);

    while (PXI_IsCallbackReady(PXI_TAG_NVRAM, 1) == 0) {
    }

    PXI_SetFifoRecvCallback(PXI_TAG_NVRAM, Callback_NVRAM);

    for (;;) {
        if (DwcBackup_RunFifoTransaction(BACKUP_START_READ, source, size, (unsigned int)dst) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }

    DC_InvalidateRange(dst, size);
    return 1;
}
