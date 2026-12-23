/* func_020062cc: init sequence. OS_SetIrqFunction(1, func_02006524) installs a
 * callback, then two OS_EnableIrqMask calls, GX_VBlankIntr(1), then a volatile
 * read of IME (0x4000208, result discarded) followed by writing 1, then
 * OS_EnableInterrupts().
 */
#include <nitro/gx.h>
#include <nitro/os_irq.h>

extern void func_02006524(void);
extern void OS_EnableInterrupts(void);

void func_020062cc(void) {
    volatile unsigned short *ime = (volatile unsigned short *)0x4000208;

    OS_SetIrqFunction(1, func_02006524);
    OS_EnableIrqMask(0x40000);
    OS_EnableIrqMask(1);
    GX_VBlankIntr(1);

    *ime;
    *ime = 1;
    OS_EnableInterrupts();
}
