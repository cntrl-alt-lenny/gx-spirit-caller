#include "../game/ov002_duel.h"

u32 Ov002_CountCardsInArea(u32 side, int kind)
{
    switch (kind) {
    case 12:
        return data_ov002_022cf08c.players[side & 1].extraCount;
    case 13:
        return data_ov002_022cf08c.players[side & 1].deckCount;
    case 14:
        return data_ov002_022cf08c.players[side & 1].graveCount;
    case 15:
        return data_ov002_022cf08c.players[side & 1].removedCount;
    case 11:
        return data_ov002_022cf08c.players[side & 1].handCount;
    }
    return data_ov002_022cf08c.players[side & 1].slots[kind].card.id != 0;
}
