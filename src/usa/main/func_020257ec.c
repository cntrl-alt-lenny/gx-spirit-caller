typedef struct {
    char pad0[0x16a];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
} Obj;

extern int func_0202582c(Obj *o);

int func_020257ec(Obj *o) {
    if (o->b0 && o->b1) {
        return func_0202582c(o) == 0;
    }
    return 0;
}
