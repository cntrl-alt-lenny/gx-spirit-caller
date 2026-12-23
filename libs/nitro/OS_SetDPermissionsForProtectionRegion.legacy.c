#include <nitro/types.h>

/* Changes who may read and write data in the protected regions: clears the bits in clearMask,
 * then sets those in setMask. Each region has four bits. C has no word for coprocessor
 * registers. */
asm void OS_SetDPermissionsForProtectionRegion(u32 clearMask, u32 setMask) {
    mrc     p15, 0, r2, c5, c0, 2
    bic     r2, r2, r0
    orr     r2, r2, r1
    mcr     p15, 0, r2, c5, c0, 2
    bx      lr
}
