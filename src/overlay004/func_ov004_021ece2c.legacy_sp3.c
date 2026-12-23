typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

typedef struct {
    u8 unk_00[0x10];
    u32 *unk_10[5];
    u32 *unk_24[5];
    u8 unk_38[0x19];
    u8 unk_51;
    u8 unk_52[4];
    u8 unk_56;
} Ov004Work;

extern u16 data_ov004_02293bb0;
extern Ov004Work *data_ov004_02293bb4;

extern int func_0208bd88(int numer, int denom);

static inline void SetObjPosition(u32 *obj, int x, int y) {
    *obj = (*obj & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021ece2c(void) {
    int y = 0x36 - func_0208bd88(data_ov004_02293bb0, 0x1c);
    int count = data_ov004_02293bb4->unk_51;
    int i;

    if (count > 5) {
        count = 5;
    }
    for (i = 0; i < count; i++) {
        SetObjPosition(data_ov004_02293bb4->unk_10[i], 0xb3, y - 2);
        SetObjPosition(data_ov004_02293bb4->unk_24[i], 0xd2, y + 1);
        y += 0x1c;
    }
    data_ov004_02293bb4->unk_56 = 1;
}
