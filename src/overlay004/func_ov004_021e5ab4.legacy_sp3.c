typedef struct {
    unsigned short x;
    unsigned short y;
} Entry;

typedef struct {
    unsigned long attr01;
} Oam;

typedef struct {
    char pad_00[0x30];
    Oam *oam;
    char pad_34[0xe9];
    unsigned char mode;
} Work;

typedef struct Task Task;

extern Work *data_ov004_02293b1c;
extern Entry data_ov004_0220906c[];
extern void func_ov004_021e4b78(int mode, int row, int value);
extern void func_ov004_02200acc(Task *task, void (*func)(void));
extern void func_ov004_021e5a04(void);

static inline void G2_GetOBJPosition(const Oam *oam, unsigned long *px, unsigned long *py) {
    *px = (oam->attr01 & 0x01ff0000) >> 16;
    *py = oam->attr01 & 0xff;
}

void func_ov004_021e5ab4(Task *task) {
    int x;
    int y;

    G2_GetOBJPosition(data_ov004_02293b1c->oam, (unsigned long *)&x, (unsigned long *)&y);
    y -= 0xc;
    if (y > data_ov004_0220906c[0].y) {
        func_ov004_021e4b78(data_ov004_02293b1c->mode, 0, y);
    } else {
        func_ov004_021e4b78(data_ov004_02293b1c->mode, 0, data_ov004_0220906c[0].y);
        func_ov004_021e4b78(data_ov004_02293b1c->mode, 1, 0xc0);
        func_ov004_02200acc(task, func_ov004_021e5a04);
    }
}
