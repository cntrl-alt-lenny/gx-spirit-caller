#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);

void Ov002_ListCardsForGraveBeastRevival(int player, int unused1, int unused2) {
    unsigned int i = 0;
    Ov002CardWord *row;
    if (gOv002_Duel.players[player & 1].graveCount > i) {
        row = gOv002_Duel.players[player & 1].grave;
        do {
            if (Card_GetType(row->id) == 0xb) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
            }
            i++;
            row++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
