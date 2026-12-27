#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForFlaggedGraveSpells(int player, int unused1, int unused2) {
    u32 i = 0;
    Ov002CardWord *card;

    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        card = data_ov002_022cf08c.players[player & 1].grave;
        do {
            if (Card_GetType(card->id) == 0x16 && card->opposingEffect && !card->fromEarlierTurn) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            card++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
