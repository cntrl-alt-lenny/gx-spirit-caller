#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int Ov002_CanFuseFromFieldOrGrave(int a, int b);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
extern void Ov002_ListCardsForHeroFusionAndMaterials(int player, int unused, int mode);
void Ov002_ListCardsForDragonsMirror(int player, int unused, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        if (i < data_ov002_022cf08c.players[player & 1].extraCount) {
            Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].extra;
            Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
            do {
                int id = row->id;
                if (Card_GetType(id) == 1 && func_ov002_021ca310(player, id) != 0 && Ov002_CanFuseFromFieldOrGrave(player, id) != 0) {
                    Ov002_AddToCardList(player, EXTRA_DECK, i);
                }
                i++;
                row++;
            } while (i < base->extraCount);
        }
    } else {
        Ov002_ListCardsForHeroFusionAndMaterials(player, unused, mode);
    }
}
