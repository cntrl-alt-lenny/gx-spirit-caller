#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsFusion(int id);

void Ov002_ListCardsForReFusion(int player, int unused1, int unused2) {
    int i;
    i = 0;
    if (gOv002_Duel.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (Card_IsFusion(gOv002_Duel.players[player & 1].grave[i].id) != 0 &&
            Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
    } while (i < gOv002_Duel.players[player & 1].graveCount);
}
