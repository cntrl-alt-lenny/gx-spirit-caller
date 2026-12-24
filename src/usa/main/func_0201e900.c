/* func_0201e900: 2-call helper. Style B with r3-spill.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    func_0201e8d4
 *     bl    func_0201d594
 *     ldmia sp!, {r3, pc}
 */

extern int func_0201e8d4(int);
extern int func_0201d594(void);

int func_0201e900(int arg0) {
    func_0201e8d4(arg0);
    return func_0201d594();
}
