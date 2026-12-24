/* func_020190b8: hard-tier forwarder — chains two void-returning calls.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    func_0201908c
 *     bl    func_0201909c
 *     ldmia sp!, {r3, pc}
 *
 * 4 ARM instructions, 0x10 bytes.
 */

extern void func_0201908c(void);
extern int func_0201909c(void);

int func_020190b8(void) {
    func_0201908c();
    return func_0201909c();
}
