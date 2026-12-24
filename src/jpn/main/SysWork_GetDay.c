/* SysWork_GetDay: hard-tier bitfield-getter — extracts the low u16 from
 * state[0x8d4] (the same 32-bit word sign-extracted by SysWork_GetPlace /
 * SysWork_GetDuelist in adjacent slots).
 *
 *     stmdb sp!, {r3, lr}
 *     bl    GetSystemWork
 *     ldr   r0, [r0, #0x8d4]
 *     mov   r0, r0, lsl #0x10
 *     mov   r0, r0, lsr #0x10
 *     ldmia sp!, {r3, pc}
 */

extern char *GetSystemWork(void);

unsigned short SysWork_GetDay(void) {
    int v = *(int *)(GetSystemWork() + 0x8d4);
    return (unsigned short)v;
}
