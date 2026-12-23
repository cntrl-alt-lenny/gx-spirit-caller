typedef unsigned char u8;
typedef unsigned int u32;

struct Work {
    u8 unk0[4];
    u8 buf[0x600];
    u8 dirty;
};

extern struct Work *data_ov004_02293c1c;
extern void func_02092904(void *p, int n);
extern void func_0208fb28(void *a, int b, u32 c);

void func_ov004_021f71b4(void)
{
    if (data_ov004_02293c1c->dirty == 0)
        return;
    func_02092904(data_ov004_02293c1c->buf, 0x600);
    func_0208fb28(data_ov004_02293c1c->buf, 0, 0x600);
    data_ov004_02293c1c->dirty = 0;
}
