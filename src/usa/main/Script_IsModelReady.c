typedef struct {
    char pad0[0x16a];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
} Obj;

extern int func_0202582c(Obj *object);

int Script_IsModelReady(Obj *object) {
    if (object->b0 && object->b1) {
        return func_0202582c(object) == 0;
    }
    return 0;
}
