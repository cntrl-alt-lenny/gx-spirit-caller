/* func_02036010: 3-call sandwich. Calls SND_GetCurrentCommandTag() to get
 * a saved value, then SND_FlushCommand(1) (intermediate), then
 * SND_WaitForCommandProc(saved). Returns last call's result.
 *
 *     stmdb sp!, {r4, lr}
 *     bl    SND_GetCurrentCommandTag
 *     mov   r4, r0
 *     mov   r0, #0x1
 *     bl    SND_FlushCommand
 *     mov   r0, r4
 *     bl    SND_WaitForCommandProc
 *     ldmia sp!, {r4, pc}
 */

extern int SND_GetCurrentCommandTag(void);
extern int SND_FlushCommand(int x);
extern int SND_WaitForCommandProc(int x);

int func_02036010(void) {
    int saved = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    return SND_WaitForCommandProc(saved);
}
