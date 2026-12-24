/* func_02013a04: 3-call helper — initialises subsystems, returns
 * SysWork_SetTime(0). Style B with r3-spill push.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    SysWork_GetTime
 *     bl    SysWork_StartNewDay
 *     mov   r0, #0x0
 *     bl    SysWork_SetTime
 *     ldmia sp!, {r3, pc}
 */

extern int SysWork_GetTime(void);
extern void SysWork_StartNewDay(void);
extern void SysWork_SetTime(int x);

void func_02013a04(void) {
    SysWork_GetTime();
    SysWork_StartNewDay();
    SysWork_SetTime(0);
}
