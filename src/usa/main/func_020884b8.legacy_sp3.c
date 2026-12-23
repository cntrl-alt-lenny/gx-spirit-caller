struct Obj {
    int pad0;
    int pad4;
    void (*f8)(void);
    struct Obj *fc;
    int pad10;
    void (*f14)(void);
    struct Obj *f18;
    char pad1c[8];
    unsigned f24;
    char pad28[0x1c];
    int f44;
    int f48;
};

extern int data_021a5054;
extern char data_021a5058[];
extern void func_0207d0d0(void *p, int a);
extern void func_02087f18(void);
extern void func_02087f88(void);

void func_020884b8(struct Obj *o)
{
    if (data_021a5054 == 0) {
        func_0207d0d0(data_021a5058, 0);
        data_021a5054 = 1;
    }
    o->f8 = func_02087f88;
    o->fc = o;
    o->f14 = func_02087f18;
    o->f18 = o;
    o->f44 = 0;
    o->f48 = 0;
    o->f24 &= ~1;
    o->f24 &= ~2;
}
