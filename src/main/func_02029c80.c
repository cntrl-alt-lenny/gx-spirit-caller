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

extern void func_0208f1c4(void);
extern void func_0208f210(void *a, int b, int n);
extern void func_0208f284(void);
extern void func_0208f38c(void);
extern void func_0208f3e4(void *a, int b, int n);
extern void func_0208f458(void);
extern void func_0208feb4(void *a, int b, u32 n);
extern void func_0208ff1c(void *a, int b, u32 n);
extern void func_02092904(void *p, int n);

int func_02029c80(Obj *o, void *a, int b, int c)
{
    int v;
    if (o->b2) {
        v = o->flags84 & 1;
    } else {
        v = o->flags90 & 1;
    }
    func_02092904(a, c);
    if (o->screen == 0) {
        if (v) {
            func_0208f458();
            func_0208f3e4(a, b, c);
            func_0208f38c();
        } else {
            func_0208ff1c(a, b, c);
        }
    } else {
        if (v) {
            func_0208f284();
            func_0208f210(a, b, c);
            func_0208f1c4();
        } else {
            func_0208feb4(a, b, c);
        }
    }
    return 1;
}
