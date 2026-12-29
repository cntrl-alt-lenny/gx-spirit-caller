#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetLevel(int id);
extern unsigned int Card_GetType(int id);

void Ov002_ListCardsForDeckBeastsUpToLevelThree(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i = 0;
    Ov002CardWord *card;
    int area;
    unsigned int id;
    if (!(i < gOv002_Duel.players[player & 1].deckCount)) {
        return;
    }
    area = DECK;
    card = gOv002_Duel.players[player & 1].deck;
    do {
        id = card->id;
        if (Card_IsMonster(id) != 0 && Card_GetType(id) == 11 && /* type 11: Beast */
                (int)Card_GetLevel(id) <= 3) {
            if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, area, i);
            }
        }
        i++;
        card++;
    } while (i < gOv002_Duel.players[player & 1].deckCount);
}
