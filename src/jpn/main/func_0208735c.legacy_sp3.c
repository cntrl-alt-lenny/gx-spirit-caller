typedef struct Obj {
    int f0;
    int pad4;
    int f8;
    int fc;
    int f10;
} Obj;

extern int func_02095c08(void);
extern int func_020954b4(void);
extern void func_02095584(int a);
extern int func_020954f4(int a);

int func_0208735c(Obj *o)
{
    int t;
    int r;
    if (o->f8 == 0) {
        r = (1 << o->f0) & func_02095c08();
        if (r == 0) {
            return r;
        }
        t = func_020954b4();
        func_02095584(1);
        return func_020954f4(t);
    }
    if (o->fc == 0) {
        func_020954f4(o->f10);
        o->fc = 1;
    }
    do {
        r = (1 << o->f0) & func_02095c08();
    } while (r != 0);
    return r;
}
