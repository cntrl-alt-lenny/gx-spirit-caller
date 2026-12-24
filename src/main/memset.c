/* memset: arg-preserving thunk via r4 (Style B variant).
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    func_020a7480
 *     mov   r0, r4
 *     ldmia sp!, {r4, pc}
 */

extern void func_020a7480(int x, int, int);

void *memset(void *x, int value, int size) {
    func_020a7480((int)x, value, size);
    return x;
}
