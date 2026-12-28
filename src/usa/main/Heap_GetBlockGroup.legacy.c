/* Heap_GetBlockGroup: byte-then-halfword cast on a halfword load at
 * negative offset. 20-byte leaf, no pool.
 *
 * Orig shape (20 bytes, 5 ARM insns):
 *
 *     ldrh  r0, [r0, #-14]               ; load u16 at *(p - 7)
 *     and   r0, r0, #0xff                ; mask low byte
 *     lsl   r0, r0, #16                  ; shift left 16
 *     lsr   r0, r0, #16                  ; shift right 16 — (u16) cast
 *     bx    lr
 *
 * The trailing `lsl #16; lsr #16` is **semantically redundant** after `and #0xff` (the value is
 * already ≤ 0xff).
 */

unsigned int Heap_GetBlockGroup(unsigned short *p) {
    /* p is offset such that p[-7] reads the u16 at byte offset -14 */
    unsigned int v = (unsigned char)*(p - 7);    /* and #0xff */
    return (unsigned short)v;                     /* lsl #16; lsr #16 */
}
