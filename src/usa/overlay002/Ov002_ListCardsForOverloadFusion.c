#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int Ov002_CanFuseFromFieldOrGrave(int a, int b);
extern void Ov002_ListCardsForHeroFusionAndMaterials(int player, int arg1, int mode);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForOverloadFusion(int player, int arg1, int mode) {
    if (mode == 0) {
        u32 i;
        Ov002CardWord *card;
        u32 count = data_ov002_022cf08c.players[player & 1].extraCount;
        i = 0;
        if (i < count) {
            card = data_ov002_022cf08c.players[player & 1].extra;
            do {
                int id = card->id;
                if (Card_GetAttribute(id) == 2 && Card_GetType(id) == 7 &&
                    func_ov002_021ca310(player, id) != 0 && Ov002_CanFuseFromFieldOrGrave(player, id) != 0) {
                    Ov002_AddToCardList(player, EXTRA_DECK, i);
                }
                i++;
                card++;
            } while (i < data_ov002_022cf08c.players[player & 1].extraCount);
        }
    } else {
        Ov002_ListCardsForHeroFusionAndMaterials(player, arg1, mode);
    }
}
