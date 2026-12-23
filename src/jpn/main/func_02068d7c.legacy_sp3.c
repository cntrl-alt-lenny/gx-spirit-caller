/* func_02068d7c -> route as func_02068d7c.legacy_sp3.c (mwcc 1.2/sp4).
 * Stack-arg marshalling forwarder: passes r0-r3 through and forwards the
 * three stacked incoming args, injecting the constant 0x80 as the 7th arg.
 * VERIFIED byte-exact vs target under sp3 (push {lr}; sub sp,#0x14). */
extern void func_02068db0(int a0, int a1, int a2, int a3, int s0, int s1, int s2, int s3);

void func_02068d7c(int a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    func_02068db0(a0, a1, a2, a3, a4, a5, 0x80, a6);
}
