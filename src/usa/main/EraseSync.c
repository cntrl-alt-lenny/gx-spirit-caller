/* EraseSync: twin of func_02036010 — same shape, different
 * middle-call value. Identical 3-call sandwich.
 *
 *     stmdb sp!, {r4, lr}
 *     bl    SND_GetCurrentCommandTag
 *     mov   r4, r0
 *     mov   r0, #0x1
 *     bl    SND_FlushCommand
 *     mov   r0, r4
 *     bl    SND_WaitForCommandProc
 *     ldmia sp!, {r4, pc}
 *
 * Asm is byte-identical shape to func_02036010 — but lives at a
 * different address with the same 3 callees. Treat as a true
 * clone.
 */

extern int SND_GetCurrentCommandTag(void);
extern int SND_FlushCommand(int x);
extern int SND_WaitForCommandProc(int x);

int EraseSync(void) {
    int saved = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    return SND_WaitForCommandProc(saved);
}
