/* Ov002_GetSlotAttack: stack-based out-param read. Reserves a
 * 0x2c-byte stack buffer, calls callee with (a, b, &buf), reads
 * buf[+0x14] as the return value. sp3 signature.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x2c
 *     add   r2, sp, #0x0
 *     bl    Ov002_ComputeCardStats
 *     ldr   r0, [sp, #0x14]
 *     add   sp, sp, #0x2c
 *     ldmia sp!, {pc}
 */

extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);

int Ov002_GetSlotAttack(int a, int b) {
    int buf[11];
    Ov002_ComputeCardStats(a, b, buf);
    return buf[5];
}
