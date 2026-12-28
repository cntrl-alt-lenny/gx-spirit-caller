#include <nitro/os_sync.h>
#include "../game/main_loop.h"

extern u8 data_027e0000[];              /* the start of the fast data memory (DTCM) */

#define IRQ_CHECK_FLAGS (*(unsigned int *)((unsigned int)data_027e0000 + 0x3ff8))
#define IRQ_VBLANK 1

/* Records the interrupt, runs the callbacks and wakes the main thread. */
void VBlank_HandleInterrupt(void) {
    gMainThread->shared.interruptFlags |= IRQ_VBLANK;
    gMainThread->shared.vblanks++;
    IRQ_CHECK_FLAGS |= IRQ_VBLANK;
    if (gMainThread->shared.soundCallback != 0) {
        gMainThread->shared.soundCallback();
    }
    if (gMainThread->shared.wirelessCallback != 0) {
        gMainThread->shared.wirelessCallback();
    }
    if (gMainThread->shared.vblank != 0) {
        gMainThread->shared.vblank();
    }
    OS_WakeupThreadDirect(gMainThread->thread);
}
