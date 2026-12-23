/* func_02033438: bit-clear with early-return-on-clear.
 *
 *     push   {r3, lr}
 *     ldr    r1, [r0, #0xeac]
 *     tst    r1, #0x1
 *     mvneq  r0, #0x0          ; if (!(p->f_eac & 1)) return -1
 *     popeq  {r3, pc}
 *     bic    r1, r1, #0x1      ; p->f_eac &= ~1
 *     str    r1, [r0, #0xeac]
 *     bl     func_02033868
 *     bl     func_0204739c
 *     mov    r0, #0x0
 *     pop    {r3, pc}
 */

extern void func_02033868(void);
extern void func_0204739c(void);

struct func_02033488_struct {
    char         _pad[0xeac];
    unsigned int f_eac;
};

int func_02033438(struct func_02033488_struct *p) {
    if (!(p->f_eac & 1)) return -1;
    p->f_eac &= ~1u;
    func_02033868();
    func_0204739c();
    return 0;
}
