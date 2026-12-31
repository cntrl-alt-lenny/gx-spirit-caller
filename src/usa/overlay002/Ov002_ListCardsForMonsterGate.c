#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"

extern int Card_IsSpecialSummonOnly(int card);

void Ov002_ListCardsForMonsterGate(int player, int unused1, int unused2) {
    unsigned int i = 0;
    if (i < gOv002_Duel.players[player & 1].deckCount) {
        do {
            int id = gOv002_Duel.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) && !Card_IsSpecialSummonOnly(id)) {
                Ov002_AddToCardList(player, DECK, i);
            }
        } while (++i < gOv002_Duel.players[player & 1].deckCount);
    }
}
