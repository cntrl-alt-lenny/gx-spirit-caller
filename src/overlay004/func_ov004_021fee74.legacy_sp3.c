struct Obj;

struct Obj {
    char pad_00[0x18];
    void (*method)(struct Obj *self, int arg);
};

void func_ov004_021fee74(struct Obj *self, int arg) {
    self->method(self, arg);
}
