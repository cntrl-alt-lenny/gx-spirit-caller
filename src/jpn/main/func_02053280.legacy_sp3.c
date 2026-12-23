extern void func_02094500(void *dst, int value, unsigned int size);
extern void func_020531bc(void *self);
extern void func_0205358c(void *self, int flags);
extern void func_020a66d8(unsigned int *table, unsigned int poly);
extern int func_020a65f4(int a, int b, int c);

struct F020532f4 {
    unsigned int size;
    unsigned int state[3];
    unsigned int other[3];
    int count;
    unsigned int flags;
    int value;
    unsigned int reserved[5];
    int crc;
};

void func_02053280(struct F020532f4 *self, int value) {
    unsigned int table[256];
    func_02094500(self, 0, 0x40);
    self->size = 0x40;
    self->count = 0;
    self->value = value;
    func_020531bc(self->state);
    func_0205358c(self->other, 0);
    func_020a66d8(table, 0xedb88320);
    self->crc = func_020a65f4((int)table, (int)self, 0x3c);
    self->flags |= 1;
}
