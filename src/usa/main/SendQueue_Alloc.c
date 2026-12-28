/* SendQueue_Alloc: indirect-call dispatcher — `p->fn_10(arg, 4)`.
 *
 *     stmdb sp!, {r3, lr}
 *     ldr r2, [r0, #0x10]      ; r2 = p->fn_10
 *     mov r0, r1                ; r0 = arg
 *     mov r1, #0x4              ; r1 = 4 (const second arg)
 *     blx r2
 *     ldmia sp!, {r3, pc}
 */

typedef int (*fn2_t)(int, int);

typedef struct {
    char  _pad[0x10];
    fn2_t fn_10;
} state_fn10_t;

int SendQueue_Alloc(state_fn10_t *p, int arg) {
    return p->fn_10(arg, 4);
}
