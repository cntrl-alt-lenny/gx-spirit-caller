/* SOCLi_SocketUnregisterList: alloc-and-init. Calls SOCLi_SocketGetNextPtr(x) and if
 * result is non-null, stores arg1->f_7c there. Returns the
 * pointer (or 0). Style A epilogue → .legacy.c.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r1
 *     bl    SOCLi_SocketGetNextPtr
 *     cmp   r0, #0x0
 *     ldrne r1, [r4, #0x7c]
 *     strne r1, [r0, #0x0]
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

extern int *SOCLi_SocketGetNextPtr(int, void *);

typedef struct {
    char _pad[0x7c];
    int  f_7c;
} state_0206e530_t;

int *SOCLi_SocketUnregisterList(int x, state_0206e530_t *p) {
    int *r = SOCLi_SocketGetNextPtr(x, p);
    if (r != 0) *r = p->f_7c;
    return r;
}
