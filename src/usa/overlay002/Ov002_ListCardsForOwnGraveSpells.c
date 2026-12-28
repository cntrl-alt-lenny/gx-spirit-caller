#include "game/ov002_areas.h"
#include "../game/ov002_chain.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForOwnGraveSpells(int player, int unused1, int unused2) {
    unsigned int i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_GetType(DUEL.players[player & 1].grave[i].id) == CARD_TYPE_SPELL) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
