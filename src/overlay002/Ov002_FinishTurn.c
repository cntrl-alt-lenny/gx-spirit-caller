#include "game/ov002_turn.h"
#include "game/card_ids.h"

extern void Ov002_EndDuelWithPlayerLoss(int loser);
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

static inline void Sweep(int player) {
    int i;
    if (DUEL.players[player & 1].handCount == 0) {
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (SLOT(player, i).faceUp != 0 && Ov002_GetSlotCardId(player, i) == 0x1740) {
                Ov002_QueueAddSlotEffect(player, i, 0x1740, 1, 0);
            }
        }
    }
}

int Ov002_FinishTurn(void) {
    int side = DUEL.turnPlayer;
    int winner;

    switch (DUEL.stepState) {
    case 0:
        Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CLEAR_TURN_FLAGS, 0, 0, 0);
        DUEL.stepState++;
        return 0;
    case 1:
        Sweep(1 - side);
        DUEL.stepState++;
    case 2:
        if (DUEL.duelKind == PUZZLE_DUEL) {
            Ov002_EndDuelWithPlayerLoss(side);
        } else if (DUEL.turnCount == DUEL.timeUpTurn + 3 &&
                   DUEL.players[side & 1].lifePoints != DUEL.players[(1 - side) & 1].lifePoints) {
            winner = DUEL.players[1].lifePoints > DUEL.players[0].lifePoints ? 1 : 0;
            DUEL.winner = winner == DUEL_INFO.localPlayer ? 1 : 2;
            DUEL.players[winner & 1].result = 9;
            DUEL_INFO.result = 9;
            DUEL.over = 1;
        } else {
            Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_TURN, 0, 0, 0);
        }
        DUEL.stepState++;
        return 0;
    }
    return 0;
}
