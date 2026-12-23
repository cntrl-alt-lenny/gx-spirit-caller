struct S { int pad0; char **f4; int f8; int fc; };

struct Obj {
    char pad_00[0x20];
    struct S s;
};

extern void func_02081598(struct S *a0, int a1, int a2, int a3, int a4, int a5, int flags, int x0);

void func_ov004_021fee8c(struct Obj *self, int a1, int a2, int a3, int a4, int a5, int flags, int x0)
{
    func_02081598(&self->s, a1, a2, a3, a4, a5, flags, x0);
}
