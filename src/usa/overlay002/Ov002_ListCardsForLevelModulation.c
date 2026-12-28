#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_IsLvMonster(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_PassesRevivalMarkCheck(Ov002CardWord *card);

/* The "LV" monsters in the player's grave that can be Special Summoned. */
void Ov002_ListCardsForLevelModulation(int player, int unusedCard, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        Ov002CardWord *card = &DUEL.players[player & 1].grave[i];
        int id = card->id;

        if (Card_IsMonster(id) != 0 && Card_IsLvMonster(id) != 0 &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0 &&
                Ov002_PassesRevivalMarkCheck(card) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
