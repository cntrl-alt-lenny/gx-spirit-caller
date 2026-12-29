#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

typedef unsigned short u16;
typedef unsigned int   u32;

struct Ov002Key { u32 id : 13; u32 player : 1; u32 : 8; u32 index : 8; u32 : 2; };

void Ov002_QueueRemoveFromPlayByGraveCopy(int player, void *card, int opposing) {
    struct Ov002Key *rec = (struct Ov002Key *)card;
    int flags = (opposing != 0) ? 1 : 0;
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_REMOVE_FROM_PLAY), GRAVE, (u16)flags,
            (u16)(rec->index * 2 + rec->player));
}
