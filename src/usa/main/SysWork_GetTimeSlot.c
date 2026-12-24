/* SysWork_GetTimeSlot: first hard-tier match — 2-call forwarder.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    SysWork_GetTime
 *     bl    Time_GetSlot
 *     ldmia sp!, {r3, pc}
 *
 * Calls SysWork_GetTime then Time_GetSlot, returns whatever the second call
 * returns. Has 27 callers across main/overlays — narrative
 * win: a single 4-instruction matched function resolves 27
 * previously-unresolved `bl` targets in the caller graph.
 */

extern int SysWork_GetTime(void);
extern int Time_GetSlot(int);

int SysWork_GetTimeSlot(void) {
    return Time_GetSlot(SysWork_GetTime());
}
