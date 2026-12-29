#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetLevel(int id);

/* Level 4 monsters in the deck that may be Special Summoned. */
void Ov002_ListCardsForLevelFourDeckSummon(int player, int unusedCard, int unusedFilter) {
    unsigned int i = 0;
    unsigned int count = gOv002_Duel.players[player & 1].deckCount;

    if (i < count) {
        Ov002CardWord *row = gOv002_Duel.players[player & 1].deck;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Card_GetLevel(id) == 4) {
                    if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                        Ov002_AddToCardList(player, DECK, i);
                    }
                }
            }
            i++;
            row++;
        } while (i < base->deckCount);
    }
}
