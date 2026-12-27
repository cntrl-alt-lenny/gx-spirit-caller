#include "game/ov002_command_ids.h"

typedef unsigned short u16;
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);
extern char data_ov002_022d016c[];

void Ov002_QueueHandShuffle(int player) {
    unsigned int seed = *(unsigned int *)(data_ov002_022d016c + 0xCE4);
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_HAND_SHUFFLE), (u16)seed, (u16)(seed >> 16), 0);
}
