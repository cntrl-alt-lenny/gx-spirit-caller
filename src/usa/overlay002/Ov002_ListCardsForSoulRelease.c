#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Every card in both Graveyards, the other player's first. */
void Ov002_ListCardsForSoulRelease(int player, int unused1, int unused2) {
    unsigned int i;
    int opponent = 1 - player;

    for (i = 0; i < DUEL.players[opponent & 1].graveCount; i++) {
        Ov002_AddToCardList(opponent, GRAVE, i);
    }
    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        Ov002_AddToCardList(player, GRAVE, i);
    }
}
