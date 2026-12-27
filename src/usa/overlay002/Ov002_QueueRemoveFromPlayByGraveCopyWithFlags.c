#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

typedef unsigned short u16;
typedef unsigned int   u32;

struct Ov002Key { u32 id : 13; u32 player : 1; u32 : 8; u32 index : 8; u32 : 2; };

extern void Ov002_QueueCommand(unsigned short command, unsigned short p1,
                               unsigned short p2, unsigned short p3);

/* Pass the low 16 bits of the removal flags through unchanged. */
void Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(int player, void *card, int flags) {
    struct Ov002Key *rec = (struct Ov002Key *)card;
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_REMOVE_FROM_PLAY), GRAVE, (u16)flags,
            (u16)(rec->index * 2 + rec->player));
}
