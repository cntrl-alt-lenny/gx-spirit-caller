#include "game/ov002_command_ids.h"

typedef unsigned short u16;
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);

void Ov002_QueueLoseLifePointsAsCost(int player, int amount) {
    int v;
    if (amount == 0) {
        return;
    }
    if (amount > 0xFFFF) {
        amount = 0xFFFF;
    }
    v = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(v | DUEL_CMD_LOSE_LIFE_POINTS), (u16)amount, 2, 0);
}
