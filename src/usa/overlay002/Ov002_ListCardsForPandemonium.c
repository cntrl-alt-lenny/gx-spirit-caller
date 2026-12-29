#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"

extern int Card_IsArchfiend(int id);
extern unsigned int Card_GetLevel(int id);
void Ov002_ListCardsForPandemonium(int player, int unused, int limitArg) {
    unsigned int limit = limitArg;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = gOv002_Duel.players[b0].deckCount;
    if (cnt > idx) {
        Ov002CardWord *row = gOv002_Duel.players[b0].deck;
        Ov002Player *base = &gOv002_Duel.players[b0];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && Card_IsArchfiend(id) != 0 && Card_GetLevel(id) < limit) {
                Ov002_AddToCardList(player, DECK, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
