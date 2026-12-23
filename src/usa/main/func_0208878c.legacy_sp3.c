struct S { int active; int f4; char pad8[0x18]; int f20; int f24; int f28; int f2c; };
extern struct S data_021a516c;
extern char data_021a512c[];
extern void func_02094f3c(int a, int b, int c, int d);
extern int func_020954b4(void);
extern void func_02095584(int a);
extern void func_020954f4(int a);
extern int func_020923d8(void *a, int b, int c);
extern void func_020872a4(int a);
extern void func_020872e4(int a);
extern void func_02087240(int a);
extern void func_02094ce4(int a, int b, int c, int d);

void func_0208878c(void)
{
    struct S *s = &data_021a516c;
    int ok;
    int mask;
    if (s->active == 0) {
        return;
    }
    ok = s->f2c >= 0;
    if (ok) {
        mask = 1 << s->f2c;
    } else {
        mask = 0;
    }
    func_02094f3c(s->f24, s->f28, mask, 0);
    if (ok) {
        int t = func_020954b4();
        func_02095584(1);
        func_020954f4(t);
        while (func_020923d8(data_021a512c, 0, 0) != 0) {
        }
    }
    if (s->f28 != 0) {
        func_020872a4(s->f28);
    }
    if (s->f20 != 0) {
        func_020872e4(s->f20);
    }
    if (ok) {
        func_02087240(s->f2c);
    }
    if (s->f4 == 1) {
        func_02094ce4(0, 0, 0, 0);
    }
    s->active = 0;
}
