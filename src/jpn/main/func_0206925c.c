/* func_0206925c (default mwcc 2.0/sp1p5).
 * Probe call then jump-table dispatch on p->f0. VERIFIED byte-exact:
 * the case order (2/3, 0, 1:break) + post-switch `return 0` reproduces
 * the target's dense table (cmp #3; addls pc,pc,r0,lsl#2), the body order
 * (020695c0 first, then 020692a8, then ret0), and the shared default/idx1
 * block exactly. */
extern void func_0206b574(void *p);
extern int  GsServerList_ReceiveDatagrams(void *p);
extern int  func_020695c0(void *p);

struct S { int f0; };

int func_0206925c(struct S *p) {
    func_0206b574(p);
    switch (p->f0) {
    case 2:
    case 3:
        return func_020695c0(p);
    case 0:
        return GsServerList_ReceiveDatagrams(p);
    case 1:
        break;
    }
    return 0;
}
