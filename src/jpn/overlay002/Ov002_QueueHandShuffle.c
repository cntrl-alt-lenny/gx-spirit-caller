#include "../game/ov002_turn.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

void Ov002_QueueHandShuffle(int player) {
    unsigned int seed = TURN.randomSeed;
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_HAND_SHUFFLE), (u16)seed, (u16)(seed >> 16), 0);
}
