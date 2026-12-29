#include "../game/ov002_effect_choices.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsUnion(int id);

/* List the hand card if it is a Union monster up to Level 4 that can be summoned. */
void Ov002_ListCardsForFrontlineBase(int player, int unusedCard, int handIndex) {
    int row = PLAYER_OFFSET(player);
    Ov002CardWord *hand = ((Ov002Player *)(row + (u32)&DUEL))->hand;
    int id = hand[handIndex].id;

    if (Card_IsUnion(id) == 0) {
        return;
    }
    if (Ov002_GetHandCardLevel(player, COPY(hand[handIndex])) > 4) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
