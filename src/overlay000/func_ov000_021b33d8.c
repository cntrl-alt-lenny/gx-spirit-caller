typedef struct {
    unsigned int pad[3];
    unsigned int value;
    unsigned int pad10[3];
    unsigned int :1;
    unsigned int enabled:1;
    unsigned int mode:4;
} Obj;

void func_ov000_021b33d8(Obj *obj, unsigned int value, unsigned int mode) {
    obj->value = value;
    obj->mode = mode;
    obj->enabled = 1;
}
