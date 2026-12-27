/* func_0206a9bc (default mwcc 2.0/sp1p5).
 * Teardown: run three sub-teardowns over p, then guarded-free p->f4 and
 * clear it. VERIFIED byte-exact vs target (push {r4,lr}; pop {r4,pc}). */
extern void GsServerList_Disconnect(void *p);
extern void func_0206b51c(void *p);
extern void func_02068b44(void *p);
extern void DArray_FreeArray(void *h);

struct S { int f0; void *f4; };

void func_0206a9bc(struct S *p) {
    GsServerList_Disconnect(p);
    func_0206b51c(p);
    func_02068b44(p);
    if (p->f4 != 0) DArray_FreeArray(p->f4);
    p->f4 = 0;
}
