typedef struct Obj {
    char pad_00[0xc];
    int unk_0c;
    int unk_10;
    int unk_14;
    char pad_18[0xc];
    int unk_24;
} Obj;

extern int func_0206205c(int a0, int a1);
/* the definition takes unused extra parameters; only self is passed here */
extern void func_02064790(Obj *self);

int func_02064580(Obj **a, int *b) {
    Obj *obj = *a;
    int value = *b;

    if (obj->unk_0c != 7) {
        if (func_0206205c((int)obj, value) == 0)
            return 0;
    }
    if (obj->unk_0c == 7 && obj->unk_14 == 0 && obj->unk_24 == 0) {
        func_02064790(obj);
    }
    return 1;
}
