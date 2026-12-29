#include "game/ov002_command_ids.h"
#include "../game/ov002_field.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 countsAsDestroyed : 1;
    u32 actingPlayer : 1;
    u32 destination : 4;
    u32 : 16;
} RemovalEvent;

/* Bit 0 of the flags means that an effect of the other player removes the card. */
void Ov002_QueueRemoveFromPlayByHandCopy(int player, Ov002CardWord *card, int flags) {
    RemovalEvent event = {0};

    event.copy = COPY_AT(card);
    event.player = player;
    event.countsAsDestroyed = 0;
    event.actingPlayer = player ^ ((flags & 1) > 0);
    event.destination = REMOVED;
    Ov002_QueueCommand(DUEL_CMD_REMOVE_FROM_PLAY | (player ? DUEL_CMD_PLAYER_BIT : 0), HAND, flags,
            COPY_AT(card));
    Ov002_RecordEvent(30, *(u32 *)&event);
}
