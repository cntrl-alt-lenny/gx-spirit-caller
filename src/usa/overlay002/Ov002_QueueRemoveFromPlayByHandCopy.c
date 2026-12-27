#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

struct Event {
    unsigned int copy:9;
    unsigned int player:1;
    unsigned int zero:1;
    unsigned int side:1;
    unsigned int kind:4;
    unsigned int rest:16;
};
extern void Ov002_QueueCommand(unsigned short command, unsigned short a1, unsigned short a2,
        unsigned short a3);
extern void Ov002_RecordEvent(int event, unsigned int details);
void Ov002_QueueRemoveFromPlayByHandCopy(int player, Ov002CardWord *card, int flag) {
    struct Event event = {0};
    event.copy = card->player + (card->index << 1);
    event.player = player;
    event.zero = 0;
    event.side = player ^ ((flag & 1) > 0);
    event.kind = REMOVED;
    Ov002_QueueCommand(DUEL_CMD_REMOVE_FROM_PLAY | (player ? DUEL_CMD_PLAYER_BIT : 0), HAND, flag,
            card->player + (card->index << 1));
    Ov002_RecordEvent(30, *(unsigned int *)&event);
}
