#include "../game/ov002_battle.h"

extern char gOv002_Duel_ExtraCount[];
extern unsigned int Card_GetType(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CanFuseFromHandOrField(int player, int fusionId);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Lists the Fusion monsters of type 7 that can be made from the hand and field. */
void Ov002_ListCardsForPowerBond(int player, int unusedEffectId, int unusedFilter) {
    unsigned int count =
        *(unsigned int *)(gOv002_Duel_ExtraCount + PLAYER_OFFSET(player));
    unsigned int i = 0;
    if (i < count) {
        Ov002CardWord *extra = (Ov002CardWord *)((char *)&DUEL + PLAYER_OFFSET(player) + 0x3a0);
        do {
            int id = extra[i].id;
            if (Card_GetType(id) == 7) {
                if (Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                    if (Ov002_CanFuseFromHandOrField(player, id) != 0) {
                        Ov002_AddToCardList(player, EXTRA_DECK, i);
                    }
                }
            }
            i++;
        } while (i < DUEL.players[player & 1].extraCount);
    }
}
