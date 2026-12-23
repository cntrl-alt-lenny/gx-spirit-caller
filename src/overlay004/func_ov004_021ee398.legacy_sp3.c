typedef unsigned char u8;
typedef unsigned int u32;

struct Obj {
    char pad_00[4];
    u32 *oam;
    char pad_08[0x21];
    u8 sel;
};

extern struct Obj *data_ov004_02293bb8;
extern u8 data_ov004_0220955c[];
extern u8 data_ov004_02209544[];

static inline void SetPosition(u32 *oam, int x, int y) {
    *oam = (*oam & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021ee398(void) {
    int sel = data_ov004_02293bb8->sel;
    int col = sel & 0xf;
    int row = sel >> 4;

    if ((u32)sel >= 0x20) {
        col = 0xf;
        row = 1;
    }
    SetPosition(data_ov004_02293bb8->oam, data_ov004_0220955c[col], data_ov004_02209544[row]);
}
