/* func_ov002_02222614: hard-tier forwarder — calls func_ov002_021e291c with
 * the caller's arg, then returns 0. Classic "delegate and report
 * failure/default" shape.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    func_ov002_021e291c
 *     mov   r0, #0x0
 *     ldmia sp!, {r3, pc}
 */

extern void func_ov002_021e291c(void);

int func_ov002_02222614(void *x) {
    func_ov002_021e291c();
    return 0;
}
