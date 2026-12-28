#include "game/ov002_command_ids.h"

typedef unsigned short u16;

extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);

void Ov002_QueueShowTarget(int player, int area, int copy, int index) {
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_SHOW_TARGET), area, copy, (u16)(index + 1));
}
