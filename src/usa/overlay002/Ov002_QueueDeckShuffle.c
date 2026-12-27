#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern void Ov002_QueueCommand(unsigned short command, unsigned short b,
                               unsigned short c, unsigned short d);

void Ov002_QueueDeckShuffle(int player) {
    unsigned int seed = data_ov002_022cf08c.randomSeed;
    Ov002_QueueCommand((unsigned short)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DECK_SHUFFLE),
            (unsigned short)seed, (unsigned short)(seed >> 16), 0);
}
