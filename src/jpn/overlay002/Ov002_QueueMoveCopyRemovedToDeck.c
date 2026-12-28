#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_duel.h"

extern int Ov002_FindInRemoved(u32 player, u32 copy);
extern int Card_IsFusion(int id);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);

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
