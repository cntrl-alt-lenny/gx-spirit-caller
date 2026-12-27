typedef struct {
    char pad0[0x16a];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
} Obj;

extern int func_02025880(Obj *object);

int Script_IsModelReady(Obj *object) {
    if (object->b0 && object->b1) {
        return func_02025880(object) == 0;
    }
    return 0;
}
