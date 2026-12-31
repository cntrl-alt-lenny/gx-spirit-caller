#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"

extern int Card_IsElementalHero(int id);

void Ov002_ListCardsForWroughtweiler(int player, int unused1, int unused2) {
    unsigned int i = 0;
    if (gOv002_Duel.players[player & 1].graveCount > i) {
        do {
            if (Card_IsElementalHero(gOv002_Duel.players[player & 1].grave[i].id) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
