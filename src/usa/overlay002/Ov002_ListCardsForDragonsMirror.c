#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CanFuseFromFieldOrGrave(int player, int fusionId);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
extern void Ov002_ListCardsForHeroFusionAndMaterials(int player, int unused, int mode);

/* Mode 0 lists the Dragon (type 1) Fusion monsters that can be made from the field and Graveyard;
 * other modes are passed on. */
void Ov002_ListCardsForDragonsMirror(int player, int unused, int mode) {
    if (mode == 0) {
        unsigned int i = 0;
        if (i < gOv002_Duel.players[player & 1].extraCount) {
            Ov002CardWord *card = gOv002_Duel.players[player & 1].extra;
            Ov002Player *row = &gOv002_Duel.players[player & 1];
            do {
                int id = card->id;
                if (Card_GetType(id) == 1 &&
                        Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0 &&
                        Ov002_CanFuseFromFieldOrGrave(player, id) != 0) {
                    Ov002_AddToCardList(player, EXTRA_DECK, i);
                }
                i++;
                card++;
            } while (i < row->extraCount);
        }
    } else {
        Ov002_ListCardsForHeroFusionAndMaterials(player, unused, mode);
    }
}
