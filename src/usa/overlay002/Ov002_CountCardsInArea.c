#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

u32 Ov002_CountCardsInArea(u32 side, int kind)
{
    switch (kind) {
    case EXTRA_DECK:
        return data_ov002_022cf08c.players[side & 1].extraCount;
    case DECK:
        return data_ov002_022cf08c.players[side & 1].deckCount;
    case GRAVE:
        return data_ov002_022cf08c.players[side & 1].graveCount;
    case REMOVED:
        return data_ov002_022cf08c.players[side & 1].removedCount;
    case HAND:
        return data_ov002_022cf08c.players[side & 1].handCount;
    }
    return data_ov002_022cf08c.players[side & 1].slots[kind].card.id != 0;
}
