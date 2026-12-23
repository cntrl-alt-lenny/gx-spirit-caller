/* NNS_SndHeapDestroy: 2-call helper — calls NNS_SndHeapClear(p) then
 * NNS_FndDestroyFrmHeap(*p). Style B with r4-spill (preserve p across
 * first call to deref afterwards).
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    NNS_SndHeapClear
 *     ldr   r0, [r4, #0x0]
 *     bl    NNS_FndDestroyFrmHeap
 *     ldmia sp!, {r4, pc}
 */

extern int NNS_SndHeapClear(void *p);
extern int NNS_FndDestroyFrmHeap(int x);

int NNS_SndHeapDestroy(int *p) {
    NNS_SndHeapClear(p);
    return NNS_FndDestroyFrmHeap(*p);
}
