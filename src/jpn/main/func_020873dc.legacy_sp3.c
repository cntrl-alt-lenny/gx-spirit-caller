struct Obj { int f0; int pad4; int f8; int fc; int f10; };

extern int func_02095460(int a);
extern int func_02095c08(void);

int func_020873dc(struct Obj *o)
{
    if (o->f8 == 0) {
        return 0;
    }
    if (o->fc == 0) {
        if (func_02095460(o->f10) == 0) {
            return 1;
        }
        o->fc = 1;
    }
    if ((1 << o->f0) & func_02095c08()) {
        return 1;
    }
    o->f8 = 0;
    return 0;
}
