/* Time_GetSlotBit: return `1 << Time_GetSlot(arg)`.
 *
 *     stmdb sp!, {r3, lr}
 *     bl Time_GetSlot
 *     mov r1, #0x1
 *     mov r0, r1, lsl r0    ; r0 = 1 << r0 (= 1 << result)
 *     ldmia sp!, {r3, pc}
 */

extern int Time_GetSlot(int arg);

int Time_GetSlotBit(int arg) {
    return 1 << Time_GetSlot(arg);
}
