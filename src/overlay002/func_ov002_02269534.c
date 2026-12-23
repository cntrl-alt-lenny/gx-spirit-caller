typedef unsigned short u16;

struct Slot {
    char pad0[8];
    u16 f8;
    char padA[0x14 - 0xa];
};

struct Player {
    int lp;
    char pad4[0x30 - 4];
    struct Slot slots[5];
    char pad94[0x868 - 0x94];
};

struct State {
    char pad0[0xe0];
    int e0;
    char pade4[0xcec - 0xe4];
    int cec;
    int cf0;
    int cf4;
    char padcf8[0xd00 - 0xcf8];
    int d00;
    int d04;
    char padd08[0xd20 - 0xd08];
    int d20;
};

struct Val {
    int v;
    char pad[0x864];
};

struct Ctx {
    int f0;
    int f4;
    char pad8[0x228 - 8];
    int f228;
};

extern struct State data_ov002_022d016c;
extern struct Player data_ov002_022cf16c[2];
extern struct Val data_ov002_022cf178[2];
extern struct Val data_ov002_022cf198[2];
extern struct Ctx data_ov002_022cd73c;

extern void func_ov002_021b01f4(int arg0);
extern int func_ov002_021b9ecc(int player, int idx);
extern void func_ov002_021d479c(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

static inline void Sweep(int player)
{
    int i;
    if (data_ov002_022cf178[player & 1].v == 0) {
        for (i = 0; i <= 4; i++) {
            if (data_ov002_022cf16c[player & 1].slots[i].f8 != 0 &&
                func_ov002_021b9ecc(player, i) == 0x1740) {
                func_ov002_021d59cc(player, i, 0x1740, 1, 0);
            }
        }
    }
}

int func_ov002_02269534(void)
{
    int side = data_ov002_022d016c.cec;
    int winner;

    switch (data_ov002_022d016c.d20) {
    case 0:
        func_ov002_021d479c((side ? 0x8000 : 0) | 3, 0, 0, 0);
        data_ov002_022d016c.d20++;
        return 0;
    case 1:
        Sweep(1 - side);
        data_ov002_022d016c.d20++;
    case 2:
        if (data_ov002_022d016c.d04 == 3) {
            func_ov002_021b01f4(side);
        } else if (data_ov002_022d016c.cf0 == data_ov002_022d016c.cf4 + 3 &&
                   data_ov002_022cf16c[side & 1].lp != data_ov002_022cf16c[(1 - side) & 1].lp) {
            winner = data_ov002_022cf16c[1].lp > data_ov002_022cf16c[0].lp ? 1 : 0;
            data_ov002_022d016c.d00 = winner == data_ov002_022cd73c.f4 ? 1 : 2;
            data_ov002_022cf198[winner & 1].v = 9;
            data_ov002_022cd73c.f228 = 9;
            data_ov002_022d016c.e0 = 1;
        } else {
            func_ov002_021d479c((side ? 0x8000 : 0) | 4, 0, 0, 0);
        }
        data_ov002_022d016c.d20++;
        return 0;
    }
    return 0;
}
