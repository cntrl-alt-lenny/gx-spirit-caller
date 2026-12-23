/* NNSi_FndFinalizeHeap: 2-call composition. Result of first call (in r0)
 * + arg-preserved-via-r4-as-r1 → second call.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    FindListContainHeap
 *     mov   r1, r4
 *     bl    NNS_FndRemoveListObject
 *     ldmia sp!, {r4, pc}
 */

extern int FindListContainHeap(int a);
extern int NNS_FndRemoveListObject(int a, int b);

int NNSi_FndFinalizeHeap(int x) {
    return NNS_FndRemoveListObject(FindListContainHeap(x), x);
}
