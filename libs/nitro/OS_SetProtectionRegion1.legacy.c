#include <nitro/types.h>

/* Sets the base address and size of protected region 1, packed in one word. C has no word for
 * coprocessor registers. */
asm void OS_SetProtectionRegion1(u32 baseAndSize) {
    mcr     p15, 0, r0, c6, c1, 0
    bx      lr
}
