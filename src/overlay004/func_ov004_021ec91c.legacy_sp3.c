struct Byte {
    unsigned char value;
};

struct Work {
    char pad_00[8];
    int unk_08;
};

extern struct Byte data_ov004_022094b0;
extern struct Work *data_ov004_02293bb4;
extern void func_ov004_021f7178(int a, int b, int c);

void func_ov004_021ec91c(void) {
    struct Byte b = data_ov004_022094b0;
    func_ov004_021f7178(data_ov004_02293bb4->unk_08, b.value, b.value);
}
