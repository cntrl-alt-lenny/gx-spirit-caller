#include "../game/ov002_chain.h"
#include "../game/ov002_effect_choices.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

/* List the hand card if it is a monster that can be summoned, with the Level that the running
 * effect keeps in targets[2]. */
void Ov002_ListCardsForARivalAppears(int player, int unusedCard, int handIndex) {
    int row = PLAYER_OFFSET(player);
    Ov002CardWord *hand = ((Ov002Player *)(row + (u32)&DUEL))->hand;
    int id = hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Ov002_GetHandCardLevel(player, COPY(hand[handIndex])) != EFFECTS.effect->targets[2]) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
