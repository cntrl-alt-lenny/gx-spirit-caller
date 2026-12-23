typedef struct {
    char pad0[0x38];
    int unk38;
    char pad3c[0x40 - 0x3c];
    unsigned short unk40;
    char pad42[0x51 - 0x42];
    unsigned char unk51;
    char pad52[0x59 - 0x52];
    unsigned char unk59;
} Work;

extern unsigned short data_ov004_02293bb0;
extern Work *data_ov004_02293bb4;

extern void func_ov004_021eccb0(void);
extern void func_ov004_021f8be8(int a);
extern int func_ov004_02200b60(int a, void (*fn)(void), int b, int c);

void func_ov004_021ec958(void) {
    if (data_ov004_02293bb0 == data_ov004_02293bb4->unk40 || data_ov004_02293bb4->unk51 <= 4) {
        if (data_ov004_02293bb4->unk59 != 0) {
            return;
        }
        func_ov004_021f8be8(9);
        data_ov004_02293bb4->unk59 = 1;
    } else {
        func_ov004_021f8be8(0x13);
        data_ov004_02293bb4->unk38 = func_ov004_02200b60(0, func_ov004_021eccb0, 0, 0x78);
    }
}
