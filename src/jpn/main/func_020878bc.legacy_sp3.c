typedef struct { char pad[0x1c]; int f1c; } Inner;
typedef struct {
    char pad0[4];
    Inner *p;
    char pad8[0x24];
    char f2c;
    char pad2d[2];
    char f2f;
    int f30;
    char pad34[8];
    unsigned char f3c;
} Obj;
extern void func_0209517c(int a);
extern void func_02094fe0(int a, int b, int c);
extern void func_02087794(Obj *o);
extern int func_020954b4(void);

void func_020878bc(Obj *o)
{
    Inner *p = o->p;
    func_0209517c(o->f3c);
    if (p->f1c != 0) {
        func_02094fe0(o->f3c, 0xffff, p->f1c);
    }
    func_02087794(o);
    o->f30 = func_020954b4();
    o->f2f = 1;
    o->f2c = 1;
}
