/* func_020139a0: first hard-tier match — 2-call forwarder.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    SysWork_GetTime
 *     bl    Time_GetSlotBit
 *     ldmia sp!, {r3, pc}
 *
 * Calls SysWork_GetTime then Time_GetSlotBit, returns whatever the second call
 * returns. Has 1 callers across main/overlays — narrative
 * win: a single 4-instruction matched function resolves 1
 * previously-unresolved `bl` targets in the caller graph.
 */

extern int SysWork_GetTime(void);
extern int Time_GetSlotBit(int);

void func_020139a0(void) {
    Time_GetSlotBit(SysWork_GetTime());
}
