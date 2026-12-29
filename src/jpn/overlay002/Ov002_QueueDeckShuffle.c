#include "game/ov002_command_ids.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

#include "../game/ov002_duel.h"

void Ov002_QueueDeckShuffle(int player) {
    unsigned int seed = gOv002_Duel.randomSeed;
    Ov002_QueueCommand((unsigned short)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DECK_SHUFFLE),
            (unsigned short)seed, (unsigned short)(seed >> 16), 0);
}
