/* VBlank_StartInterrupt: init sequence. OS_SetIrqFunction(1, VBlank_HandleInterrupt) installs a
 * callback, then two OS_EnableIrqMask calls, GX_VBlankIntr(1), then a volatile
 * read of IME (0x4000208, result discarded) followed by writing 1, then
 * OS_EnableInterrupts().
 */
#include "../game/irq_control.h"
#include "../game/scene.h"
#include <nitro/gx.h>
#include <nitro/os_irq.h>

void VBlank_StartInterrupt(void) {
    volatile unsigned short *ime = (volatile unsigned short *)0x4000208;

    OS_SetIrqFunction(1, VBlank_HandleInterrupt);
    OS_EnableIrqMask(0x40000);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);

    *ime;
    *ime = 1;
    OS_EnableInterrupts();
}
