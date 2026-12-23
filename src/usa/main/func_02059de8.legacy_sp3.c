typedef struct {
    void *a, *b, *c, *d, *e, *f;
    char pad18[0xb0];
    void *g;
    char padcc[0x24];
} Res;
typedef struct { char pad[0xc]; Res * res; } Owner;
typedef struct { char pad[0x100]; int enabled; } Context;
extern void func_02059d1c(Owner *p);
extern int func_02045398(int a);
extern int func_02055268(void *self);
int func_02059de8(Context **ctx, Owner *p, Res *src) {
    Res *copy;
    if ((*ctx)->enabled == 0) return 1;
    func_02059d1c(p);
    p->res = (Res *)func_02045398(0xf0);
    copy = p->res;
    if (copy != 0) {
        *copy = *src;
        p->res->a = (void *)func_02055268(src->a);
        p->res->b = (void *)func_02055268(src->b);
        p->res->c = (void *)func_02055268(src->c);
        p->res->d = (void *)func_02055268(src->d);
        p->res->e = (void *)func_02055268(src->e);
        p->res->f = (void *)func_02055268(src->f);
        p->res->g = (void *)func_02055268(src->g);
    }
    return p->res != 0;
}


