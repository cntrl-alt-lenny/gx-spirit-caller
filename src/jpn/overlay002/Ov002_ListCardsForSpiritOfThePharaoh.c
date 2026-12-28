#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_GetFrame(int id);
extern u32 Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* Lists the monsters in the Graveyard with card frame 0, of Level 2 or lower and of the same type as
 * the effect's card, that can be Special Summoned. */
void Ov002_ListCardsForSpiritOfThePharaoh(int player, int effectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        int id = DUEL.players[player & 1].grave[i].id;

        if (Card_IsMonster(id) != 0) {
            if (Card_GetFrame(id) == 0) {
                if (Card_GetType(id) == Card_GetType(effectId)) {
                    if ((int)Card_GetLevel(id) <= 2) {
                        if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                            Ov002_AddToCardList(player, GRAVE, i);
                        }
                    }
                }
            }
        }
    }
}
