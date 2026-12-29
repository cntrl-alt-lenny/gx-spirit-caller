#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_fusion_recipe.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern int Card_HasSameName(int first, int second);
void Ov002_ListCardsForCentrifugalField(int player, int unused, int key) {
    int i;
    int j;
    int count;
    int id;
    Ov002CardWord *row;
    unsigned int side;
    count = Ov002_GetFusionMaterialCount(key);
    side = player & 1;
    i = 0;
    if (gOv002_Duel.players[side].graveCount > i) {
    row = gOv002_Duel.players[side].grave;
    do {
        id = row->id;
        for (j = 0; j < count; j++) {
            if (Card_HasSameName(Ov002_GetFusionMaterialRequirement(key, j), id) != 0) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                    break;
                }
            }
        }
        i++;
        row++;
    } while (i < gOv002_Duel.players[side].graveCount);
}
}
