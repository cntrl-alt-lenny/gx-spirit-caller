/* stmdb sp!, {r3, lr}
 *     ldr   r2, [r0, #0x14]               ; ← r2, not r1
 *     cmp   r2, #0x0
 *     movne r0, #0x1
 *     ldmneia sp!, {r3, pc}
 *     bl    func_ov002_021f4994
 *     ldmia sp!, {r3, pc}
 */

extern int func_ov002_021f4994(void *p, int x);

typedef struct {
    char _pad[0x14];
    int  f_14;
} state_ov002_021fbba8_t;

int func_ov002_021fbab8(state_ov002_021fbba8_t *p, int x) {
    if (p->f_14 != 0) return 1;
    return func_ov002_021f4994(p, x);
}
