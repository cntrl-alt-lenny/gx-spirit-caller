/* func_02013990: first hard-tier match — 2-call forwarder.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    func_020190f0
 *     bl    func_02013964
 *     ldmia sp!, {r3, pc}
 *
 * Calls func_020190f0 then func_02013964, returns whatever the second call
 * returns. Has 27 callers across main/overlays — narrative
 * win: a single 4-instruction matched function resolves 27
 * previously-unresolved `bl` targets in the caller graph.
 */

extern void func_020190f0(void);
extern int func_02013964(void);

int func_02013990(void) {
    func_020190f0();
    return func_02013964();
}
