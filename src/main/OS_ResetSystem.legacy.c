/* OS_ResetSystem: if a raw system halfword at 0x027ffc40 reads 2, run
 * OS_HaltForever. Then feed OS_GetLockID's result to CARD_LockRom, run
 * MI_StopDma for modes 0-3, reset flags via OS_SetIrqMask/
 * OS_ResetRequestIrqMask, stash a0 at raw address 0x027ffc20, and finish with
 * OSi_SendToPxi(0x10)/OSi_DoResetSystem(). */

#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_lock.h>

extern void OS_HaltForever(void);
extern void CARD_LockRom(unsigned short lockId);
extern void OSi_SendToPxi(int a0);
extern void OSi_DoResetSystem(void);

void OS_ResetSystem(unsigned int arg) {
    if (*(volatile unsigned short *)0x027ffc40 == 2) {
        OS_HaltForever();
    }
    CARD_LockRom((unsigned short)OS_GetLockID());
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    *(unsigned int *)0x027ffc20 = arg;
    OSi_SendToPxi(0x10);
    OSi_DoResetSystem();
}
