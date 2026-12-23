extern void func_020945f4(void *dst, int val, int size);

typedef struct Work {
    unsigned char buf0[0x100];
    unsigned char buf100[0x100];
    unsigned char unk200[0x8b0];
    struct Work *self;
} Work;

extern Work *data_ov004_02293c6c;

void func_ov004_021fcf58(void)
{
    func_020945f4(data_ov004_02293c6c->buf100, 0, 0x100);
    func_020945f4(data_ov004_02293c6c->buf0, 0, 0x100);
    data_ov004_02293c6c->self = data_ov004_02293c6c;
}
