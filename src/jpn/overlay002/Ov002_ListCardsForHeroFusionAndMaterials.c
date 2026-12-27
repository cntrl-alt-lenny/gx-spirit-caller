#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsElementalHero(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_GetFieldOrGraveFusionAction(int player, int area, int index);
extern int Ov002_CanFuseFromFieldOrGrave(int a, int b);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForHeroFusionAndMaterials(int player, int unused, int mode)
{
    if (mode == 0) {
        u32 i = 0;
        if (i < data_ov002_022cf08c.players[player & 1].extraCount) {
            Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].extra;
            do {
                int id = row->id;
                if (Card_IsElementalHero(id) != 0 && func_ov002_021ca310(player, id) != 0 && Ov002_CanFuseFromFieldOrGrave(player, id) != 0) {
                    Ov002_AddToCardList(player, EXTRA_DECK, i);
                }
                i++;
                row++;
            } while (i < data_ov002_022cf08c.players[player & 1].extraCount);
        }
    } else {
        int k;
        for (k = 0; k <= 4; k++) {
            if (Ov002_GetFieldOrGraveFusionAction(player, k, 0) != 0)
                Ov002_AddToCardList(player, k, 0);
        }
        if (Ov002_CanRemoveFromGrave(player, player) != 0) {
            u32 j = 0;
            if (j < data_ov002_022cf08c.players[player & 1].graveCount) {
                do {
                    if (Ov002_GetFieldOrGraveFusionAction(player, GRAVE, j) != 0)
                        Ov002_AddToCardList(player, GRAVE, j);
                    j++;
                } while (j < data_ov002_022cf08c.players[player & 1].graveCount);
            }
        }
    }
}
