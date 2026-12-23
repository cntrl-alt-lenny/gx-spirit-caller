extern void *func_ov002_0229cc4c(void *dst, int size);

typedef struct A {
    int pad0[2];
    int f8;
    int fc;
    char pad10[0x224 - 0x10];
    int f224;
    int f228;
} A;

typedef struct B {
    char pad[0xcf8];
    int fcf8;
    char pad2[0xd0c - 0xcfc];
    int fd0c;
} B;

extern char data_ov002_022cd220[];
extern char data_ov002_022cd23c[];
extern char data_ov002_022cd314[];
extern char data_ov002_022cd444[];
extern A data_ov002_022cd65c;
extern char data_ov002_022cd888[];
extern char data_ov002_022cdb98[];
extern char data_ov002_022ce1a8[];
extern char data_ov002_022ce870[];
extern char data_ov002_022cf08c[];
extern B data_ov002_022d008c;

void func_ov002_021ae6d8(void) {
    func_ov002_0229cc4c(data_ov002_022cf08c, 0x1dc0);
    func_ov002_0229cc4c(data_ov002_022cdb98, 0x610);
    func_ov002_0229cc4c(data_ov002_022ce870, 0x81c);
    func_ov002_0229cc4c(data_ov002_022cd220, 0x1c);
    func_ov002_0229cc4c(data_ov002_022ce1a8, 0x6c8);
    func_ov002_0229cc4c(data_ov002_022cd314, 0x130);
    func_ov002_0229cc4c(data_ov002_022cd23c, 0xd8);
    func_ov002_0229cc4c(data_ov002_022cd444, 0x218);
    func_ov002_0229cc4c(data_ov002_022cd888, 0x310);
    if (data_ov002_022cd65c.f8 == 2 || data_ov002_022cd65c.fc == 2) {
        data_ov002_022d008c.fd0c = 1;
    }
    data_ov002_022d008c.fcf8 = 7;
    data_ov002_022cd65c.f224 = 0;
    data_ov002_022cd65c.f228 = 0;
}
