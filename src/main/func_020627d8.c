/* func_020627d8: 2-call helper passing the same arg to both
 * (using r4 to preserve across the first call). Style B.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r0
 *     bl    Gt2_CloseAllConnections
 *     mov   r0, r4
 *     bl    Gt2_FreeSocket
 *     ldmia sp!, {r4, pc}
 */

extern void Gt2_CloseAllConnections(int x);
extern void Gt2_FreeSocket(int self);

void func_020627d8(int x) {
    Gt2_CloseAllConnections(x);
    Gt2_FreeSocket(x);
}
