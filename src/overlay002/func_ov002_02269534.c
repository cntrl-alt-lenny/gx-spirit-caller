#include "game/ov002_duel.h"

struct Ctx {
    int f0;
    int f4;
    char pad8[0x228 - 8];
    int f228;
};

extern struct Ctx data_ov002_022cd73c;

extern void func_ov002_021b01f4(int arg0);
extern int func_ov002_021b9ecc(int player, int idx);
extern void func_ov002_021d479c(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

static inline void Sweep(int player)
{
    int i;
    if (data_ov002_022cf16c.players[player & 1].handCount == 0) {
        for (i = 0; i <= 4; i++) {
            if (data_ov002_022cf16c.players[player & 1].slots[i].active != 0 &&
                func_ov002_021b9ecc(player, i) == 0x1740) {
                func_ov002_021d59cc(player, i, 0x1740, 1, 0);
            }
        }
    }
}

int func_ov002_02269534(void)
{
    int side = data_ov002_022cf16c.turnPlayer;
    int winner;

    switch (data_ov002_022cf16c.stepState) {
    case 0:
        func_ov002_021d479c((side ? 0x8000 : 0) | 3, 0, 0, 0);
        data_ov002_022cf16c.stepState++;
        return 0;
    case 1:
        Sweep(1 - side);
        data_ov002_022cf16c.stepState++;
    case 2:
        if (data_ov002_022cf16c.duelKind == 3) {
            func_ov002_021b01f4(side);
        } else if (data_ov002_022cf16c.turnCount == data_ov002_022cf16c.timeUpTurn + 3 &&
                   data_ov002_022cf16c.players[side & 1].lifePoints != data_ov002_022cf16c.players[(1 - side) & 1].lifePoints) {
            winner = data_ov002_022cf16c.players[1].lifePoints > data_ov002_022cf16c.players[0].lifePoints ? 1 : 0;
            data_ov002_022cf16c.winner = winner == data_ov002_022cd73c.f4 ? 1 : 2;
            data_ov002_022cf16c.players[winner & 1].result = 9;
            data_ov002_022cd73c.f228 = 9;
            data_ov002_022cf16c.over = 1;
        } else {
            func_ov002_021d479c((side ? 0x8000 : 0) | 4, 0, 0, 0);
        }
        data_ov002_022cf16c.stepState++;
        return 0;
    }
    return 0;
}
