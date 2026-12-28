#include "../game/ov002_turn.h"
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);

void Ov002_QueueHandShuffle(int player) {
    unsigned int seed = TURN.randomSeed;
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_HAND_SHUFFLE), (u16)seed, (u16)(seed >> 16), 0);
}
