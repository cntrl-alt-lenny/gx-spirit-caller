/* WaveArcTableDisposeCallback: arg-shuffle + 2-call composition.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r1, r2                       ; r1 = arg2
 *     mov   r4, r0                       ; save arg0
 *     mov   r2, r3                       ; r2 = arg3
 *     bl    DisposeCallback                ; (arg0, arg2, arg3)
 *     mov   r0, r4
 *     bl    SND_DestroyWaveArc                ; (arg0)
 *     ldmia sp!, {r4, pc}
 */

extern int DisposeCallback(int a, int b, int c);
extern int SND_DestroyWaveArc(int x);

int WaveArcTableDisposeCallback(int a, int unused, int b, int c) {
    DisposeCallback(a, b, c);
    return SND_DestroyWaveArc(a);
}
