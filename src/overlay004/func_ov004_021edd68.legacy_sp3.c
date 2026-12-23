typedef struct {
    char pad0[0x40];
    unsigned short unk40;
    char pad42[0x51 - 0x42];
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
} Work;

extern unsigned short data_ov004_02293bb0;
extern Work *data_ov004_02293bb4;

extern int func_0208bde0(int numer, int denom);
extern void func_ov004_021f7954(int type, int height, int x, int y, int position);

void func_ov004_021edd68(void) {
    int type;
    int position = 0;

    data_ov004_02293bb4->unk40 = (data_ov004_02293bb4->unk51 - 4) * 0x1c;
    if (data_ov004_02293bb4->unk51 <= 4) {
        type = 0;
        data_ov004_02293bb4->unk53 = 0;
    } else if (data_ov004_02293bb4->unk51 <= 8) {
        data_ov004_02293bb4->unk53 = 0x1f;
        type = 1;
    } else {
        data_ov004_02293bb4->unk53 = 0x37;
        type = 2;
    }
    if (type != 0) {
        position = func_0208bde0(data_ov004_02293bb0 * data_ov004_02293bb4->unk53, data_ov004_02293bb4->unk40);
    }
    func_ov004_021f7954(type, 0x55, 0xec, 0x3f, position);
}
