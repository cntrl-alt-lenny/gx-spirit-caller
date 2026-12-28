/* Cartridge_InitSharedInfo: once at start-up, reads the header of the cartridge in the slot, keeps what
 * identifies it, and lets the other processor look at the slot too. */
#include "../game/cartridge_slot.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/os_irq.h>

#define REG_POSTFLG (*(volatile unsigned short *)0x04000300)
#define REG_IME (*(volatile unsigned short *)0x04000208)
#define REG_EXMEMCNT (*(volatile unsigned short *)0x04000204)
#define MEMORY_PRIORITY 0x8000

#define CARTRIDGE_HEADER_PART 0x80 /* what is read starts here */
#define INFO_IS_SET (*(unsigned char *)0x027fff9a)
#define CARTRIDGE_IS_IN (*(unsigned char *)0x027fff9b)

extern int gCtrdgSharedInfoInitDone;               /* this function has run */
extern CartridgeHeader gCtrdgHeaderBuffer;
extern unsigned char gCartridgeHeader_Logo[];   /* the same, from 4 on */
extern void DC_FlushAll(void);

void Cartridge_InitSharedInfo(void) {
    CartridgeLock lock;
    CartridgeAccessCycle previous;
    unsigned int oldMask;
    int priority;
    unsigned int ime;
    int i;

    if (gCtrdgSharedInfoInitDone != 0) {
        return;
    }
    gCtrdgSharedInfoInitDone = 1;
    if ((REG_POSTFLG & 1) == 0) {
        return;
    }
    oldMask = OS_SetIrqMask(0x40000); /* only messages from the other processor */
    ime = REG_IME;
    REG_IME = 1;
    Cartridge_WaitForLock(gCtrdgInitState.lockId, &lock);
    priority = (REG_EXMEMCNT & MEMORY_PRIORITY) >> 15;
    CTRDGi_ChangeLatestAccessCycle((int *)&previous);
    REG_EXMEMCNT &= ~MEMORY_PRIORITY;
    DC_InvalidateRange((void *)((int)&gCtrdgHeaderBuffer + CARTRIDGE_HEADER_PART), 0x40);
    MI_DmaCopy16(1, (void *)(0x08000000 + CARTRIDGE_HEADER_PART),
        (unsigned char *)&gCtrdgHeaderBuffer + CARTRIDGE_HEADER_PART, 0x40);
    REG_EXMEMCNT = (REG_EXMEMCNT & ~MEMORY_PRIORITY) | (priority << 15);
    CTRDGi_RestoreAccessCycle(&previous);
    CTRDGi_UnlockByProcessor(gCtrdgInitState.lockId, (int *)&lock);
    if (CARTRIDGE_IS_IN != 0 || INFO_IS_SET == 0) {
        CartridgeHeader *header = &gCtrdgHeaderBuffer;
        CartridgeInfo *info = CARTRIDGE_INFO;

        info->moduleId = header->moduleId;
        for (i = 0; i < 3; i++) {
            info->unk02[i] = header->unkb5[i];
        }
        info->makerCode = header->makerCode;
        info->gameCode = header->gameCode;
        CARTRIDGE_IS_IN = Cartridge_CheckIdentity() != 0;
        INFO_IS_SET = 1;
    }
    Copy32((const void *)0xffff0020, gCartridgeHeader_Logo, 0x9c);
    DC_FlushAll();
    Cartridge_SendFifoWord((((unsigned int)&gCtrdgHeaderBuffer - 0x02000000) >> 5 << 6) | 1);
    while (gCtrdgInitState.infoIsReady != 1) {
        WaitByLoop(1);
    }
    REG_IME;
    REG_IME = ime;
    OS_SetIrqMask(oldMask);
}
