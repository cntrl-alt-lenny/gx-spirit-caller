#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_GetFusionMaterialCount(int fusionId);
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);
extern int Card_HasSameName(int first, int second);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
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
    if (data_ov002_022cf08c.players[side].graveCount > i) {
    row = data_ov002_022cf08c.players[side].grave;
    do {
        id = row->id;
        for (j = 0; j < count; j++) {
            if (Card_HasSameName(Ov002_GetFusionMaterialRequirement(key, j), id) != 0) {
                if (func_ov002_021c3304(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                    break;
                }
            }
        }
        i++;
        row++;
    } while (i < data_ov002_022cf08c.players[side].graveCount);
}
}
