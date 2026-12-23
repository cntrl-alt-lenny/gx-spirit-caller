typedef struct {
    int f0;
    unsigned short f4, f6, f8;
    unsigned char bytes[6];
    unsigned short mode, len;
    unsigned char data[32];
    unsigned short extra;
} Msg;

typedef struct {
    char pad0[0x1648];
    Msg msg;
} Work;

extern Work *data_ov004_02293c2c;
extern int func_0209eb48(int a0, Msg *msg);
extern void func_ov004_021f7c54(unsigned short *packet);

int func_ov004_021f7de8(void) {
    return func_0209eb48((int)func_ov004_021f7c54, &data_ov004_02293c2c->msg) == 2;
}
