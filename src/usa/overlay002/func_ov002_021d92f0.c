typedef unsigned short u16;

typedef struct {
    int v;
    char pad[0x10];
} Ent;

typedef struct {
    Ent e[1];
    char pad[0x868 - 0x14];
} Grp;

extern Grp data_ov002_022cf0c8[];

extern int func_ov002_021b9dec(void);
extern int func_0203124c();
extern void func_ov002_021d46ac(u16 a, u16 b, u16 c, int d);

void func_ov002_021d92f0(int a, int b, int c)
{
    int v;

    func_ov002_021b9dec();
    if (func_0203124c() == 0) {
        return;
    }
    v = *(int *)((char *)&data_ov002_022cf0c8[a & 1] + b * 0x14);
    if (c > 0) {
        func_ov002_021d46ac((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, 1);
    } else if (v > 0) {
        func_ov002_021d46ac((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, 1);
    }
}
