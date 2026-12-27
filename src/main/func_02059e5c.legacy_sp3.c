typedef struct {
    void *a, *b, *c, *d, *e, *f;
    char pad18[0xb0];
    void *g;
    char padcc[0x24];
} Res;
typedef struct { char pad[0xc]; Res * res; } Owner;
typedef struct { char pad[0x100]; int enabled; } Context;
extern void func_02059d90(Owner *p);
extern void *GsMem_Alloc(int size);
extern char *Gs_DuplicateString(void *self);
int func_02059e5c(Context **ctx, Owner *p, Res *src) {
    Res *copy;
    if ((*ctx)->enabled == 0) return 1;
    func_02059d90(p);
    p->res = (Res *)GsMem_Alloc(0xf0);
    copy = p->res;
    if (copy != 0) {
        *copy = *src;
        p->res->a = Gs_DuplicateString(src->a);
        p->res->b = Gs_DuplicateString(src->b);
        p->res->c = Gs_DuplicateString(src->c);
        p->res->d = Gs_DuplicateString(src->d);
        p->res->e = Gs_DuplicateString(src->e);
        p->res->f = Gs_DuplicateString(src->f);
        p->res->g = Gs_DuplicateString(src->g);
    }
    return p->res != 0;
}


