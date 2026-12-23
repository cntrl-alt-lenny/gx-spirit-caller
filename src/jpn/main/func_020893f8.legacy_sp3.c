typedef struct Obj {
    char pad0[0x10];
    int off10;
    int len14;
    int off18;
    int len1c;
    int off20;
    int len24;
    char pad28[0xc];
    char strm[0x50];
    void *p84;
    void *p88;
    void *p8c;
} Obj;

extern int func_02097db0(void *strm, int off, int sel);
extern int func_02097e1c(void *file, void *dst, int length);
extern void *func_02089714(void *a, int n, void *cb, void *obj, int z);
extern void func_02088efc(void);
extern void func_02088f08(void);
extern void func_02088f14(void);

int func_020893f8(Obj *o, void *ctx, int flag)
{
    int n;
    if (!func_02097db0(o->strm, 0, 0)) return 0;
    if (func_02097e1c(o->strm, o, 0x30) != 0x30) return 0;
    if (ctx) {
        o->p8c = func_02089714(ctx, o->len1c, func_02088f14, o, 0);
        if (!o->p8c) return 0;
        if (!func_02097db0(o->strm, o->off18, 0)) return 0;
        n = func_02097e1c(o->strm, o->p8c, o->len1c);
        if (n != o->len1c) return 0;
        o->p84 = func_02089714(ctx, o->len24, func_02088f08, o, 0);
        if (!o->p84) return 0;
        if (!func_02097db0(o->strm, o->off20, 0)) return 0;
        n = func_02097e1c(o->strm, o->p84, o->len24);
        if (n != o->len24) return 0;
        if (flag && o->len14) {
            o->p88 = func_02089714(ctx, o->len14, func_02088efc, o, 0);
            if (!o->p88) return 0;
            if (!func_02097db0(o->strm, o->off10, 0)) return 0;
            n = func_02097e1c(o->strm, o->p88, o->len14);
            if (n != o->len14) return 0;
        }
    }
    return 1;
}
