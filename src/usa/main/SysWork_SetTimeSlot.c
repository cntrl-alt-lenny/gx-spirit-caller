/* SysWork_SetTimeSlot: thin 2-call helper. Calls SysWork_GetTimeSlot(arg),
 * then returns SysWork_SetTime(arg << 4). Style B.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    SysWork_GetTimeSlot
 *     mov   r0, r4, lsl #0x4
 *     bl    SysWork_SetTime
 *     ldmia sp!, {r4, pc}
 */

extern int SysWork_GetTimeSlot(void);
extern void SysWork_SetTime(int x);

void SysWork_SetTimeSlot(int x) {
    SysWork_GetTimeSlot();
    SysWork_SetTime(x << 4);
}
