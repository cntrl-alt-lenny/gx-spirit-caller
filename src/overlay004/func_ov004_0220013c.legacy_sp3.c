#include "ov004_setup_ui.h"

#define REG_IME (*(volatile u16 *)0x04000208)

#define IRQ_VBLANK 0x1

typedef void (*IrqHandler)(void);

/* What the settings program found and puts back when it ends. */
extern IrqHandler data_ov004_02293ca8;
extern u32 data_ov004_02293cac;

/* Sets which interrupts are enabled, and the handler of some. */
extern u32 func_0209065c(u32 mask);
extern void func_020907b4(u32 mask, IrqHandler handler);

/* Switches interrupts off and returns what the switch was. */
static inline BOOL DisableInterrupts(void) {
    u16 enabled = REG_IME;

    REG_IME = 0;
    return enabled;
}

/* Puts the game's interrupts back. */
void func_ov004_0220013c(void) {
    DisableInterrupts();
    func_0209065c(data_ov004_02293cac);
    func_020907b4(IRQ_VBLANK, data_ov004_02293ca8);
}
