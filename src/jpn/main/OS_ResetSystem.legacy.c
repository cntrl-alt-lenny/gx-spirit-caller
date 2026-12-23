#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_lock.h>

extern void func_02093b08(void);
extern void CARD_LockRom(unsigned short v);
extern void OSi_SendToPxi(int a0);
extern void OSi_DoResetSystem(void);

void OS_ResetSystem(void *a0) {
    if (*(volatile unsigned short *)0x027ffc40 == 2) {
        func_02093b08();
    }
    CARD_LockRom((unsigned short)OS_GetLockID());
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    *(void **)0x027ffc20 = a0;
    OSi_SendToPxi(0x10);
    OSi_DoResetSystem();
}
