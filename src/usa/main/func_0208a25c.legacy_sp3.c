typedef unsigned char u8;

struct R { char pad0[6]; u8 f6; u8 f7; };
struct H { char pad0[0x18]; int f18; };

extern void *func_02087920(void *list, int idx, int id);
extern void *func_020877dc(int idx, void *n);
extern int func_02089fb4(void *a, int b, void *c, int d, int *out);
extern int func_0208a0fc(int a, int b, void *c, int d, struct H **out);
extern void func_02087914(void *n);
extern void func_020878bc(void *n, void *p, int a, int b);
extern void func_02087da8(void *o, int v);
extern void func_02087d44(void *o, int v);
extern void func_02087c28(void *o, int v);

int func_0208a25c(void *o, int idx, void *a2, int id, struct R *r, int a5)
{
    struct H *h;
    int sp8;
    void *n = func_02087920(o, idx, id);
    void *q;
    if (n == 0) {
        return 0;
    }
    q = func_020877dc(idx, n);
    if (func_02089fb4(a2, 6, q, 0, &sp8) != 0) {
        func_02087914(n);
        return 0;
    }
    if (func_0208a0fc(a5, 1, q, 0, &h) != 0) {
        func_02087914(n);
        return 0;
    }
    func_020878bc(n, (char *)h + h->f18, 0, sp8);
    func_02087da8(o, r->f6);
    func_02087d44(o, r->f7);
    func_02087c28(o, a5);
    return 1;
}
