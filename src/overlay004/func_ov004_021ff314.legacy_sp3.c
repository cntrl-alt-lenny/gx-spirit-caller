struct Heap;

struct Manager {
    char pad_000[0x788];
    struct Heap *heap;
};

struct Obj {
    char pad_00[0x30];
    void *buffer;
};

extern struct Manager *data_ov004_02293c84;
extern void func_ov004_021fe96c(struct Heap *heap, void *ptr);
extern void func_ov004_022004bc(void *ptr);

void func_ov004_021ff314(struct Obj *self) {
    func_ov004_022004bc(self->buffer);
    func_ov004_021fe96c(data_ov004_02293c84->heap, self);
}
