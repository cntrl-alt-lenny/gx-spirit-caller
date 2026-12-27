typedef struct {
    char _pad0[0x8];
    char *x8;
    char *xc;
} Sub;

typedef struct {
    char _pad0[0x8];
    Sub *x8;
    int xc;
    char *x10;
    int x14;
    char *x18;
} Entry;

typedef struct {
    char _pad0[0x104];
    int x104;
} Owner;

extern void GsMem_Free(void *block);
extern int func_0205d600(int **p, Entry *e);

int func_02058818(Owner **pp, Entry *e) {
    Owner *o = *pp;

    if (e->x8 != 0 && o->x104 == 0) {
        GsMem_Free(e->x8->x8);
        e->x8->x8 = 0;
        GsMem_Free(e->x8->xc);
        e->x8->xc = 0;
        GsMem_Free(e->x8);
        e->x8 = 0;
    }
    GsMem_Free(e->x10);
    e->x10 = 0;
    GsMem_Free(e->x18);
    e->x18 = 0;
    e->x14 = 0;
    if (e->xc == 0 || (o->x104 == 1 && e->x8 == 0)) {
        func_0205d600((int **)pp, e);
        return 0;
    }
    return 1;
}
