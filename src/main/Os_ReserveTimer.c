/* Os_ReserveTimer: set bit `arg` in halfword at `gOsReservedTimers`.
 *
 *     ldr  r1, .L_0209309c
 *     mov  r2, #0x1
 *     ldrh r3, [r1, #0x0]
 *     orr  r0, r3, r2, lsl r0     ; r0 = old | (1 << arg)
 *     strh r0, [r1, #0x0]
 *     bx   lr
 *  .L_0209309c: .word gOsReservedTimers
 */

extern unsigned short gOsReservedTimers;

void Os_ReserveTimer(int bit) {
    gOsReservedTimers |= (1u << bit);
}
