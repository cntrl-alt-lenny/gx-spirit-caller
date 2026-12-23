/* func_02078de0: side-effect halfword load + return (u32)p[-1] << 16.
 *
 *     ldrh r1, [r0, #0x0]                  ; side-effect read of p[0]
 *     ldrh r0, [r0, #-0x2]                 ; r0 = p[-1]
 *     mov  r0, r0, lsl #0x10               ; r0 <<= 16
 *     bx   lr
 */

unsigned int func_02078de0(volatile unsigned short *p) {
    (void)p[0];
    return (unsigned int)p[-1] << 16;
}
