struct Obj02200acc;

typedef unsigned int u32;

struct Ctx02293b1c {
    char pad_0[0x30];
    u32 *unk_30;
    char pad_34[0x11d - 0x34];
    unsigned char unk_11d;
};

extern struct Ctx02293b1c *data_ov004_02293b1c;
extern void func_ov004_021e4b78(int a, int b, int c);
extern void func_ov004_02200acc(struct Obj02200acc *obj, int value);
extern void func_ov004_021e4154(void);

static inline void GetObjPosition(const u32 *oam, u32 *px, u32 *py) {
    *px = (*oam & 0x1ff0000) >> 16;
    *py = *oam & 0xff;
}

void func_ov004_021e4234(struct Obj02200acc *obj) {
    int x;
    int y;

    GetObjPosition(data_ov004_02293b1c->unk_30, (u32 *)&x, (u32 *)&y);
    y += 0xc;
    func_ov004_021e4b78(data_ov004_02293b1c->unk_11d, 0, y);
    if (y >= 0xc0) {
        func_ov004_02200acc(obj, (int)func_ov004_021e4154);
    }
}
