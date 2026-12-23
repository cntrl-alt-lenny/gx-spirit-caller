typedef struct {
    char pad0[0x38];
    int unk38;
    char pad3c[0x40 - 0x3c];
    unsigned short unk40;
    char pad42[0x53 - 0x42];
    unsigned char unk53;
} Work;

extern unsigned short data_ov004_02293bb0;
extern Work *data_ov004_02293bb4;

extern int func_0208bd88(int numer, int denom);
extern int func_0208bde0(int numer, int denom);
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021ecbe4(void);
extern void func_ov004_021ece2c(void);
extern void func_ov004_021ed0f0(void);
extern void func_ov004_021f78b0(void);
extern void func_ov004_021f78c8(void);
extern void func_ov004_021f78e0(int a);
extern void func_ov004_02200aac(int a, int b);

void func_ov004_021eccb0(int a) {
    int rem;

    func_ov004_021f78b0();
    func_ov004_021e3bb8();
    data_ov004_02293bb0 += 4;
    rem = func_0208bd88(data_ov004_02293bb0, 0x1c);
    if (rem >= 4) {
        func_ov004_021ece2c();
        return;
    }
    data_ov004_02293bb0 -= rem;
    func_ov004_021ed0f0();
    func_ov004_021f78e0(func_0208bde0(data_ov004_02293bb0 * data_ov004_02293bb4->unk53, data_ov004_02293bb4->unk40));
    func_ov004_021f78c8();
    func_ov004_021ecbe4();
    data_ov004_02293bb4->unk38 = 0;
    func_ov004_02200aac(0, a);
}
