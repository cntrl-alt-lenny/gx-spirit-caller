#include "../game/ov002_effect_steps.h"

void Ov002_ListCardsForTopThreeDeckCards(int player, int unusedEffectId, int unusedFilter) {
    int i = 0;
    char *row = ((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player);

    while (i < *(u32 *)(row + 0x10) && i < 3) {
        Ov002_AddToCardList(player, DECK, i);
        i++;
    }
}
