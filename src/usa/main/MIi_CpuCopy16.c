/* The size is in bytes. Each iteration copies one halfword. */
#include <nitro/mi.h>

asm void MIi_CpuCopy16(const void *src, void *dst, unsigned int size) {
    nofralloc
    mov     ip, #0x0
copyHalfwords:
    cmp     ip, r2
    ldrlth  r3, [r0, ip]
    strlth  r3, [r1, ip]
    addlt   ip, ip, #0x2
    blt     copyHalfwords
    bx      lr
}
