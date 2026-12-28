#include "../game/irq_callback.h"

#include "ov004_wifi.h"
#include <nitro/os_irq.h>

#define PROGRAM_IRQS 0x40018        /* two timers and the other processor */

extern IrqCallback OS_GetIrqFunction(u32 mask);
extern void OS_EnableInterrupts(void);

/* Keeps the game's interrupts and sets up the program's own. */
void Ov004_InitInterrupts(void) {
    u16 enabled;

    gOv004_OldIrqMask = REG_IE;
    OS_SetIrqMask(PROGRAM_IRQS);
    OS_EnableIrqMask(IRQ_VBLANK);
    gOv004_OldVBlankHandler = OS_GetIrqFunction(IRQ_VBLANK);
    OS_SetIrqFunction(IRQ_VBLANK, (IrqHandler)Ov004_HandleVBlank);
    OS_ResetRequestIrqMask(IRQ_VBLANK);
    enabled = REG_IME;
    REG_IME = 1;
    OS_EnableInterrupts();
}
