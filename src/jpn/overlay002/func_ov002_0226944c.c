#include "../game/ov002_duel.h"

struct Ctx {
    int f0;
    int f4;
};

extern struct Ctx gOv002_DuelInfo;

extern void Ov002_EndDuelWithPlayerLoss(int arg0);
extern int Ov002_GetSlotCardId(int player, int idx);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern int Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);

static inline void Sweep(int player)
{
    int i;
    if (gOv002_Duel.players[player & 1].handCount == 0) {
        for (i = 0; i <= 4; i++) {
            if (gOv002_Duel.players[player & 1].slots[i].active != 0 &&
                Ov002_GetSlotCardId(player, i) == 0x1740) {
                Ov002_QueueAddSlotEffect(player, i, 0x1740, 1, 0);
            }
        }
    }
}

int Ov002_FinishTurn(void)
{
    int side = gOv002_Duel.turnPlayer;
    int winner;

    switch (gOv002_Duel.stepState) {
    case 0:
        Ov002_QueueCommand((side ? 0x8000 : 0) | 3, 0, 0, 0);
        gOv002_Duel.stepState++;
        return 0;
    case 1:
        Sweep(1 - side);
        gOv002_Duel.stepState++;
    case 2:
        if (gOv002_Duel.duelKind == 3) {
            Ov002_EndDuelWithPlayerLoss(side);
        } else if (gOv002_Duel.turnCount == gOv002_Duel.timeUpTurn + 3 &&
                   gOv002_Duel.players[side & 1].lifePoints != gOv002_Duel.players[(1 - side) & 1].lifePoints) {
            winner = gOv002_Duel.players[1].lifePoints > gOv002_Duel.players[0].lifePoints ? 1 : 0;
            gOv002_Duel.winner = winner == gOv002_DuelInfo.f4 ? 1 : 2;
            gOv002_Duel.players[winner & 1].result = 9;
            gOv002_Duel.over = 1;
        } else {
            Ov002_QueueCommand((side ? 0x8000 : 0) | 4, 0, 0, 0);
        }
        gOv002_Duel.stepState++;
        return 0;
    }
    return 0;
}
