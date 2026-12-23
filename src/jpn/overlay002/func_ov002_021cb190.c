typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 a;
    u16 b;
    char pad[0x808];
    int c;
} In;

typedef struct {
    char pad0[0xd0];
    u32 flags;
    char pad1[0xcec - 0xd4];
    int idx;
    char pad2[0xd0c - 0xcf0];
    int cond;
    char pad3[0xd2c - 0xd10];
    int x;
    int y;
} St;

extern In data_ov002_022ce870;
extern St data_ov002_022d008c;
extern int data_ov002_022cd664[];

extern void func_ov002_021c0f30(int a, int b);
extern int func_ov002_0229acd0(int a, int b, int c, int d);

void func_ov002_021cb190(void)
{
    int r0 = (data_ov002_022ce870.a & 0x8000) ? 1 : 0;
    int r1 = data_ov002_022ce870.b;

    if (data_ov002_022d008c.cond == 0 || data_ov002_022cd664[data_ov002_022d008c.idx] != 2) {
        data_ov002_022d008c.x = 0xb;
        data_ov002_022d008c.y = 0;
    }
    func_ov002_021c0f30(r0, r1);
    data_ov002_022d008c.flags &= ~2;
    func_ov002_0229acd0(0x24, 0, 0, 0);
    data_ov002_022ce870.c = 0;
}
