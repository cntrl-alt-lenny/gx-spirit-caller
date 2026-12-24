/* get48bits_2: the digits p[0] and p[-1] as the top of a 48-bit number.
 *
 *     ldrh r1, [r0, #0x0]                  ; upper half: p[0]
 *     ldrh r0, [r0, #-0x2]                 ; lower half: p[-1] << 16
 *     mov  r0, r0, lsl #0x10               ; r0 <<= 16
 *     bx   lr
 *
 * The caller, CPSi_big_div, reads r0 and r1 as one 64-bit number: p[0] is
 * its upper half, so this is no unused read. No C with a 64-bit result has
 * matched yet; `volatile` stands in for it here and is not proved.
 */

unsigned int get48bits_2(volatile unsigned short *p) {
    (void)p[0];
    return (unsigned int)p[-1] << 16;
}
