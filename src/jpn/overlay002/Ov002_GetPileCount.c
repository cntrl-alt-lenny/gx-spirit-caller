#include "../game/ov002_field.h"
#include "../game/ov002_card_search.h"

int Ov002_GetPileCount(int player, int area) {
    switch (area) {
    case EXTRA_DECK:
        return DUEL.players[player & 1].extraCount;
    case DECK:
        return DUEL.players[player & 1].deckCount;
    case GRAVE:
        return DUEL.players[player & 1].graveCount;
    case REMOVED:
        return DUEL.players[player & 1].removedCount;
    default:
        return 0;
    }
}
