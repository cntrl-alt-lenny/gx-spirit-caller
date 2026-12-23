typedef struct {
    char pad0[8];
    void *ptrs[24];
    char pad68[8];
    unsigned short h70[24];
    unsigned short ha0[24];
    unsigned int wd0;
} Q;

typedef struct {
    char pad0[0x79];
    unsigned char n;
    char pad7a[0x98 - 0x7a];
    Q q;
} Obj;

extern void NNS_G2dTickCellAnimation(void *v, int x);
extern int func_0201e790(void *v);
extern void func_0201e7ac(void *v, int x);
extern void func_0201e798(void *v, int x);
extern int func_0201e7b8(void *v);

int func_02029970(Obj *o) {
    void *v;
    Q *q;
    unsigned short b;
    unsigned short a;
    int i;
    q = &o->q;
    for (i = 0; i < 0x18; i++) {
        if (i >= o->n) {
            continue;
        }
        if (!(q->wd0 & (1 << i))) {
            continue;
        }
        v = q->ptrs[i];
        a = q->h70[i];
        b = q->ha0[i];
        if (v == 0) {
            continue;
        }
        if (a != 0) {
            continue;
        }
        NNS_G2dTickCellAnimation(v, 0x1000);
        if (func_0201e790(v) != 0) {
            continue;
        }
        if (b & 1) {
            func_0201e7ac(v, 0);
            func_0201e798(v, 1);
        } else {
            func_0201e7ac(v, (unsigned short)(func_0201e7b8(v) - 1));
        }
    }
    return 1;
}
