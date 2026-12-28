#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* Lists the revivable cards of card type 13 in the grave, without any copy of the asking card. */
void Ov002_ListCardsForOtherPlantGraveRevival(int player, int card, int unusedArg) {
    u32 i = 0;
    Ov002CardWord *graveCard;

    if (i < DUEL.players[player & 1].graveCount) {
        graveCard = DUEL.players[player & 1].grave;
        do {
            if (Card_GetType(graveCard->id) == 13 && card != graveCard->id) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
            }
            i++;
            graveCard++;
        } while (i < DUEL.players[player & 1].graveCount);
    }
}
