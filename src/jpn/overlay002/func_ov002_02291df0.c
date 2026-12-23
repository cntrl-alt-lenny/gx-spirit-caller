typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 hp;
    u8 pad[0x868 - 4];
} Side;

extern Side data_ov002_022cf08c[];

typedef struct {
    u16 a;
    u16 side : 1;
    u16 rest : 15;
} Arg;

s32 func_ov002_02291df0(Arg *p)
{
    u32 side = p->side;

    if (data_ov002_022cf08c[(1 - side) & 1].hp <= 500) {
        return 1;
    }
    return data_ov002_022cf08c[side & 1].hp > 0x5dc;
}
