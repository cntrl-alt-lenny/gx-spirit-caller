/* CARD_IsPulledOut: returns the value stored at `data_021a8d20`. Likely
 * a global singleton pointer — the bss slot holds a pointer loaded
 * and returned verbatim.
 *
 *     ldr r0, .L_020498fc
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 *   .L_020498fc: .word data_021a8d20
 *
 * 3 ARM instructions + 1 literal-pool word, 0x10 bytes.
 */

extern void *data_021a8d20;

void *CARD_IsPulledOut(void) {
    return data_021a8d20;
}
