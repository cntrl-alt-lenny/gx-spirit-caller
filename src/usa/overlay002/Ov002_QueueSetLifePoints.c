#include "game/ov002_command_ids.h"
#include "../game/ov002_queue.h"

typedef unsigned short u16;

void Ov002_QueueSetLifePoints(int player, int lifePoints) {
    int v;
    if (lifePoints > 0xFFFF) {
        lifePoints = 0xFFFF;
    }
    v = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(v | DUEL_CMD_SET_LIFE_POINTS), (u16)lifePoints, 0, 0);
}
