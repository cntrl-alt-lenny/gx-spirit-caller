#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

/* Lists the monsters in the other player's Graveyard that the player may summon by type and attribute.
 * A Special-Summon-only monster needs its mark. */
void Ov002_ListCardsForOpponentGraveByAttribute(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;
    Ov002CardWord *card;
    Ov002Player *owner;
    int other = 1 - player;

    if (DUEL.players[other & 1].graveCount > i) {
        owner = &DUEL.players[other & 1];
        card = owner->grave;
        do {
            int id = card->id;

            if (Card_IsMonster(id) != 0 && Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                if (Card_IsSpecialSummonOnly(id) == 0 || card->marked != 0) {
                    Ov002_AddToCardList(other, GRAVE, i);
                }
            }
            i++;
            card++;
        } while (i < owner->graveCount);
    }
}
