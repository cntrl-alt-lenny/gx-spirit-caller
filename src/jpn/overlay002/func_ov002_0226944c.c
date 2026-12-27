#include "../game/ov002_duel.h"

struct Ctx {
    int f0;
    int f4;
};

extern struct Ctx data_ov002_022cd65c;

extern void Ov002_EndDuelWithPlayerLoss(int arg0);
extern int Ov002_GetSlotCardId(int player, int idx);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern int Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

static inline void Sweep(int player)
{
    int i;
    if (data_ov002_022cf08c.players[player & 1].handCount == 0) {
        for (i = 0; i <= 4; i++) {
            if (data_ov002_022cf08c.players[player & 1].slots[i].active != 0 &&
                Ov002_GetSlotCardId(player, i) == 0x1740) {
                Ov002_QueueAddSlotEffect(player, i, 0x1740, 1, 0);
            }
        }
    }
}

int Ov002_FinishTurn(void)
{
    int side = data_ov002_022cf08c.turnPlayer;
    int winner;

    switch (data_ov002_022cf08c.stepState) {
    case 0:
        Ov002_QueueCommand((side ? 0x8000 : 0) | 3, 0, 0, 0);
        data_ov002_022cf08c.stepState++;
        return 0;
    case 1:
        Sweep(1 - side);
        data_ov002_022cf08c.stepState++;
    case 2:
        if (data_ov002_022cf08c.duelKind == 3) {
            Ov002_EndDuelWithPlayerLoss(side);
        } else if (data_ov002_022cf08c.turnCount == data_ov002_022cf08c.timeUpTurn + 3 &&
                   data_ov002_022cf08c.players[side & 1].lifePoints != data_ov002_022cf08c.players[(1 - side) & 1].lifePoints) {
            winner = data_ov002_022cf08c.players[1].lifePoints > data_ov002_022cf08c.players[0].lifePoints ? 1 : 0;
            data_ov002_022cf08c.winner = winner == data_ov002_022cd65c.f4 ? 1 : 2;
            data_ov002_022cf08c.players[winner & 1].result = 9;
            data_ov002_022cf08c.over = 1;
        } else {
            Ov002_QueueCommand((side ? 0x8000 : 0) | 4, 0, 0, 0);
        }
        data_ov002_022cf08c.stepState++;
        return 0;
    }
    return 0;
}
