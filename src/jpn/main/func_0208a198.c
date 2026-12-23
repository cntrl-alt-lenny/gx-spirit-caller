typedef unsigned char u8;

struct R { int f0; char pad4[2]; u8 f6; u8 f7; };
struct H { char pad0[0x18]; int f18; };

extern void *func_02087920(void *list, int idx, int id);
extern void *func_020877dc(int idx, void *n);
extern int func_02089fb4(void *a, int b, void *c, int d, int *out);
extern void func_02087914(void *n);
extern void func_020878bc(void *n, void *p, int a, int b);
extern void func_02087da8(void *o, int v);
extern void func_02087d44(void *o, int v);
extern void func_02087c00(void *o, int a, int b);

int func_0208a198(void *o, int idx, void *a2, int id, struct R *r, struct H *h, int a6, int a7)
{
    int sp4;
    void *n = func_02087920(o, idx, id);
    if (n == 0) {
        return 0;
    }
    if (func_02089fb4(a2, 6, func_020877dc(idx, n), 0, &sp4) != 0) {
        func_02087914(n);
        return 0;
    }
    func_020878bc(n, (char *)h + h->f18, r->f0, sp4);
    func_02087da8(o, r->f6);
    func_02087d44(o, r->f7);
    func_02087c00(o, a6, a7);
    return 1;
}
