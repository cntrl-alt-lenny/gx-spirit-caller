typedef struct { int x, y, z; } Vec;
typedef struct { Vec pos; } Object;

void func_ov000_021b33f8(Object *obj, Vec pos) {
    obj->pos = pos;
}
