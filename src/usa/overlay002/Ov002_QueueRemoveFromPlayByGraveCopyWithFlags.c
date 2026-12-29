#include "../game/ov002_card_word.h"
#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

typedef unsigned short u16;
typedef unsigned int   u32;

/* Pass the low 16 bits of the removal flags through unchanged. */
void Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(int player, void *card, int flags) {
    Ov002CardWord *rec = (Ov002CardWord *)card;
    int playerBit = (player != 0) ? DUEL_CMD_PLAYER_BIT : 0;
    Ov002_QueueCommand((u16)(playerBit | DUEL_CMD_REMOVE_FROM_PLAY), GRAVE, (u16)flags,
            (u16)(rec->index * 2 + rec->player));
}
