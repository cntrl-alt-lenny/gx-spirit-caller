typedef struct {
    unsigned short x;
    unsigned short y;
} Entry;

typedef struct {
    char pad_00[0x11d];
    unsigned char mode;
} Work;

extern Work *data_ov004_02293b1c;
extern Entry data_ov004_0220906c[];
extern void func_ov004_021e4a10(int id, int on);
extern void func_ov004_021e4b78(int mode, int row, int value);

void func_ov004_021e4aec(int mode) {
    int i;
    int first;
    int second;

    first = 0;
    second = 0;

    data_ov004_02293b1c->mode = mode;
    for (i = 0; i < 4; i++) {
        func_ov004_021e4b78(mode, i, data_ov004_0220906c[i * 12].y);
    }
    if (mode == 2) {
        first = 1;
    } else if (mode == 1) {
        second = 1;
    }
    func_ov004_021e4a10(0x2f, first);
    func_ov004_021e4a10(0x30, second);
}
