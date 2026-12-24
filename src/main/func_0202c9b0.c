/* func_0202c9b0: returns the value stored at `gCardText`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 *     ldr r0, .L_020498fc
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 *   .L_020498fc: .word gCardText
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *gCardText;

void *func_0202c9b0(void) {
    return gCardText;
}
