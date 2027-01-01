#include "game/card_service.h"
#include "game/shared_work.h"
#include "game/system_start.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_lock.h>

#define IRQ_IPC_RECEIVE 0x40000 /* a message from the other processor */
#define RESET_COMMAND 0x10      /* OSi_CommonCallback waits for the same number */

extern void OS_HaltForever(void);

/* Starts the program again, with `parameter` left for it. A program that came without a card cannot
 * do that and stops here. */
void OS_ResetSystem(unsigned int parameter) {
    if (BOOT_SOURCE == BOOT_WITHOUT_CARD) {
        OS_HaltForever();
    }
    CARD_LockRom((unsigned short)OS_GetLockID());
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
    OS_SetIrqMask(IRQ_IPC_RECEIVE);
    OS_ResetRequestIrqMask(-1);
    RESET_PARAMETER = parameter;
    OSi_SendToPxi(RESET_COMMAND);
    OSi_DoResetSystem();
}
