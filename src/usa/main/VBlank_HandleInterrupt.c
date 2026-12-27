#include <nitro/os_sync.h>
#include "../game/main_loop.h"

extern u8 data_027e0000[];

/* Record the interrupt, run the callbacks and wake the main thread. */
void VBlank_HandleInterrupt(void) {
    data_02103cc4->shared.interruptFlags |= 1;
    data_02103cc4->shared.vblanks++;
    *(unsigned int *)((unsigned int)data_027e0000 + 0x3ff8) |= 1;
    if (data_02103cc4->shared.soundCallback != 0) {
        data_02103cc4->shared.soundCallback();
    }
    if (data_02103cc4->shared.wirelessCallback != 0) {
        data_02103cc4->shared.wirelessCallback();
    }
    if (data_02103cc4->shared.vblank != 0) {
        data_02103cc4->shared.vblank();
    }
    OS_WakeupThreadDirect(data_02103cc4->thread);
}
