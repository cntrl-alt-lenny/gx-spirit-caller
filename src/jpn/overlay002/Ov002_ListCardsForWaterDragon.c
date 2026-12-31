#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern int Card_HasSameName(int first, int second);

void Ov002_ListCardsForWaterDragon(int player, int unused, int code) {
    unsigned int i = 0;
    Ov002CardWord *e;
    if (gOv002_Duel.players[player & 1].graveCount > i) {
        e = gOv002_Duel.players[player & 1].grave;
        do {
            if (Card_HasSameName(e->id, code) != 0 &&
                Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
            }
            i++;
            e++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
