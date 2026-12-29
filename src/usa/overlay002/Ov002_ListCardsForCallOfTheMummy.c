#include "../game/ov002_effect_choices.h"
#include "../game/ov002_summon_rules.h"

enum { TYPE_ZOMBIE = 2 };

extern u32 Card_GetType(int id);

/* List the hand card if it is a Zombie that can be summoned. */
void Ov002_ListCardsForCallOfTheMummy(int player, int unusedCard, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_GetType(id) != TYPE_ZOMBIE) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
