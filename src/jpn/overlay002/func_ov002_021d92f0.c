#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_0203124c(int);
extern void Ov002_QueueCommand(u16 command, u16 b, u16 c, u16 d);

void func_ov002_021d92f0(int a, int b, int c)
{
    int v;

    if (func_0203124c(Ov002_GetSlotCardId(a, b)) == 0) {
        return;
    }
    v = data_ov002_022cf08c.players[a & 1].slots[b].counter;
    if (c > 0) {
        Ov002_QueueCommand((a != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS, b,
                (short)c, 1);
    } else if (v > 0) {
        Ov002_QueueCommand((a != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS, b,
                (short)c, 1);
    }
}
