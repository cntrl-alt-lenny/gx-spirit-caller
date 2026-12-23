#include "ov004_wifi.h"

#define REG_IME (*(volatile u16 *)0x04000208)

#define IRQ_VBLANK 0x1

typedef void (*IrqHandler)(void *);

/* What the settings program found and puts back when it ends. */
extern IrqHandler data_ov004_02293a48;
extern u32 data_ov004_02293a4c;

/* Sets which interrupts are enabled, and the handler of some. */
extern u32 func_02090574(u32 mask);
extern void func_020906cc(u32 mask, IrqHandler handler);

/* Switches interrupts off and returns what the switch was. */
static inline BOOL DisableInterrupts(void) {
    u16 enabled = REG_IME;

    REG_IME = 0;
    return enabled;
}

/* Puts the game's interrupts back. */
void func_ov004_021ffedc(void) {
    DisableInterrupts();
    func_02090574(data_ov004_02293a4c);
    func_020906cc(IRQ_VBLANK, data_ov004_02293a48);
}
