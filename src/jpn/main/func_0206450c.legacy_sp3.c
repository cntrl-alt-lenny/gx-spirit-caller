typedef struct Obj {
    char pad_00[0xc];
    int unk_0c;
    int unk_10;
    int unk_14;
    char pad_18[0xc];
    int unk_24;
} Obj;

extern int func_02061fe8(int a0, int a1);
/* the definition takes unused extra parameters; only self is passed here */
extern void func_0206471c(Obj *self);

int func_0206450c(Obj **a, int *b) {
    Obj *obj = *a;
    int value = *b;

    if (obj->unk_0c != 7) {
        if (func_02061fe8((int)obj, value) == 0)
            return 0;
    }
    if (obj->unk_0c == 7 && obj->unk_14 == 0 && obj->unk_24 == 0) {
        func_0206471c(obj);
    }
    return 1;
}
