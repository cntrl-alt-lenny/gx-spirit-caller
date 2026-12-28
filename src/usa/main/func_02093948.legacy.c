#include <nitro/types.h>

/* How many zero bits the word has above its highest set bit; 32 for zero. No C is known that gives
 * the clz instruction. Each region has its own file. */
asm u32 Os_CountLeadingZeros(u32 bits) {
    clz     r0, r0
    bx      lr
}
