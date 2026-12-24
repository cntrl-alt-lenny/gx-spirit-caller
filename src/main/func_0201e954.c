/* func_0201e954: 2-call helper. Style B with r3-spill.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    func_0201e928
 *     bl    func_0201d5e8
 *     ldmia sp!, {r3, pc}
 */

extern int func_0201e928(int);
extern int func_0201d5e8(void);

int func_0201e954(int arg0) {
    func_0201e928(arg0);
    return func_0201d5e8();
}
