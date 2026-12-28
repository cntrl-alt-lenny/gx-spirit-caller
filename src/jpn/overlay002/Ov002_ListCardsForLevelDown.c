#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_GetLvFamily(int id);
extern int Card_IsMonster(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_PassesRevivalMarkCheck(Ov002CardWord *card);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* `filter` holds a card id in its low half and a grave's owner in its high half. Lists the
 * monsters of that grave with the same LV family and a lower level. */
void Ov002_ListCardsForLevelDown(int player, int unusedCard, int filter) {
    unsigned int packed = filter;
    int graveOwner = (unsigned short)(packed >> 16);
    int id = (unsigned short)packed;
    int level = (int)Card_GetLevel(id);
    int family = Card_GetLvFamily(id);
    unsigned int i = 0;
    unsigned int count = gOv002_Duel.players[graveOwner & 1].graveCount;

    if (count > i) {
        int card;
        Ov002CardWord *row = gOv002_Duel.players[graveOwner & 1].grave;
        /* The last test reads the same place in the player's own grave. */
        Ov002CardWord *own = gOv002_Duel.players[player & 1].grave;
        Ov002Player *base = &gOv002_Duel.players[graveOwner & 1];
        do {
            card = row->id;
            if (Card_IsMonster(card) != 0 && (int)Card_GetLevel(card) < level &&
                    family == Card_GetLvFamily(card) && Ov002_IsSummonTypeAndAttributeAllowed(player, card) != 0 &&
                    Ov002_PassesRevivalMarkCheck(own) != 0) {
                Ov002_AddToCardList(graveOwner, GRAVE, i);
            }
            i++;
            row++;
            own++;
        } while (i < base->graveCount);
    }
}
