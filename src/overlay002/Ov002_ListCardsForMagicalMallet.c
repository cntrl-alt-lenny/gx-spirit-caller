#include "game/ov002_areas.h"
#include "game/ov002_list_actions.h"

/* Every card in the hand may be chosen. */
void Ov002_ListCardsForMagicalMallet(int player, int unusedEffectId, int handIndex) {
    Ov002_AddToCardList(player, HAND, handIndex);
}
