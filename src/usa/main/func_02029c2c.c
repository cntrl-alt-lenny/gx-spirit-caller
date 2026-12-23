typedef unsigned int u32;
typedef struct {
    char pad0[0x84];
    u32 flags84;
    char pad88[8];
    u32 flags90;
    char pad94[0xf8];
    short screen;
    char pad18e[0xc];
    unsigned short b0:1, b1:1, b2:1, rest19a:13;
} Obj;

extern void func_0208f0dc(void);
extern void func_0208f128(void *a, int b, int n);
extern void func_0208f19c(void);
extern void func_0208f2a4(void);
extern void func_0208f2fc(void *a, int b, int n);
extern void func_0208f370(void);
extern void func_0208fdcc(void *a, int b, u32 n);
extern void func_0208fe34(void *a, int b, u32 n);
extern void func_0209281c(void *p, int n);

int func_02029c2c(Obj *o, void *a, int b, int c)
{
    int v;
    if (o->b2) {
        v = o->flags84 & 1;
    } else {
        v = o->flags90 & 1;
    }
    func_0209281c(a, c);
    if (o->screen == 0) {
        if (v) {
            func_0208f370();
            func_0208f2fc(a, b, c);
            func_0208f2a4();
        } else {
            func_0208fe34(a, b, c);
        }
    } else {
        if (v) {
            func_0208f19c();
            func_0208f128(a, b, c);
            func_0208f0dc();
        } else {
            func_0208fdcc(a, b, c);
        }
    }
    return 1;
}
