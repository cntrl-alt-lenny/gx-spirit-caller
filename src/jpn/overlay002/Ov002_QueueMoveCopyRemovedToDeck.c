#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

extern int Card_IsFusion(int id);

/* Returns a removed card to the deck, or a Fusion Monster to the extra deck. */
int Ov002_QueueMoveCopyRemovedToDeck(u32 player, u32 copy) {
    u32 area;
    u16 side;
    u16 destination;

    if (Ov002_FindInRemoved(player, copy) >= 0) {
        area = Card_IsFusion(gOv002_Duel.records[copy].id) ? EXTRA_DECK : DECK;
        side = player & 1;
        /* area and player, as (area << 1) | player */
        destination = (u16)(((area << 27) >> 26) | side);
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                (u16)(((copy << 22) >> 16) | (side | (REMOVED << 1))), destination, 0);
        return 1;
    }
    return 0;
}
