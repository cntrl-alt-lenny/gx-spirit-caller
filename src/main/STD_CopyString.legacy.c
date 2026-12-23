/* STD_CopyString: strcpy-like copy loop (char is signed). Leaf, no
 * stack frame.
 *
 *     ldrsb r2, [r1]
 *     mov   r3, r0
 *     cmp   r2, #0x0
 *     beq   .L_120
 *   .L_10c:
 *     ldrsb r2, [r1]
 *     strb  r2, [r0], #0x1
 *     ldrsb r2, [r1, #0x1]!
 *     cmp   r2, #0x0
 *     bne   .L_10c
 *   .L_120:
 *     mov   r1, #0x0
 *     strb  r1, [r0]
 *     mov   r0, r3
 *     bx    lr
 */

char *STD_CopyString(char *dst, const char *src) {
    char *result = dst;
    while (*src) *dst++ = *src++;
    *dst = 0;
    return result;
}
