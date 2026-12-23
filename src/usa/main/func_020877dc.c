struct Ent { char pad0[0xc]; int list[6]; };
struct Q { int f0; int f4; struct Q *f8; struct Q *fc; };

extern struct Ent data_021a4bd4[];
extern struct Q *func_0207cef4(int *list, int prev);
extern void func_0207cf0c(int *list, struct Q *n);
extern void func_0208977c(struct Q *p);

struct Q *func_020877dc(int idx, struct Q *o)
{
    struct Ent *e = &data_021a4bd4[idx];
    struct Q *n = func_0207cef4(e->list, 0);
    if (n == 0) {
        return 0;
    }
    func_0207cf0c(e->list, n);
    n->fc = o;
    o->f8 = n;
    func_0208977c(n->f8);
    return n->f8;
}
