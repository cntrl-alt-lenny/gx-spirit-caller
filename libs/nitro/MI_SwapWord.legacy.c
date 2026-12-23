#include <nitro/types.h>

/* Writes value to dst and returns what was there, in one step that nothing can interrupt. C has
 * no word for the swap instruction. */
asm u32 MI_SwapWord(u32 value, volatile u32 *dst) {
    swp     r0, r0, [r1]
    bx      lr
}
