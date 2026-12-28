#include "../game/ov002_effect_choices.h"

extern int Card_IsRitualMonster(int id);
/* Can the player Special Summon this card from the grave? */
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* List the Ritual Monsters in the player's own grave that can be summoned. */
void Ov002_ListCardsForFulfillmentOfTheContract(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    u32 graveIndex;
    Ov002CardWord *card;

    graveIndex = 0;
    if (DUEL.players[side].graveCount <= graveIndex) {
        return;
    }
    card = DUEL.players[side].grave;
    do {
        if (Card_IsRitualMonster(card->id) != 0) {
            if (Ov002_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
                Ov002_AddToCardList(player, GRAVE, graveIndex);
            }
        }
        graveIndex++;
        card++;
    } while (graveIndex < DUEL.players[side].graveCount);
}
