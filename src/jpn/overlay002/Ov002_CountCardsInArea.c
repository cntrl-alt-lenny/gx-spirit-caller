#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"

u32 Ov002_CountCardsInArea(u32 side, int kind)
{
    switch (kind) {
    case EXTRA_DECK:
        return gOv002_Duel.players[side & 1].extraCount;
    case DECK:
        return gOv002_Duel.players[side & 1].deckCount;
    case GRAVE:
        return gOv002_Duel.players[side & 1].graveCount;
    case REMOVED:
        return gOv002_Duel.players[side & 1].removedCount;
    case HAND:
        return gOv002_Duel.players[side & 1].handCount;
    }
    return gOv002_Duel.players[side & 1].slots[kind].card.id != 0;
}
