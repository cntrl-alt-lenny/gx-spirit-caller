#include "../game/ov002_chain.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

#define TYPE_BEAST 11               /* Inferred from the cards that ask for it. */

extern u32 Card_GetType(int id);

/* Tests one hand card: a Beast that passes the summon check, with the Level that
 * Ov002_ResolveBeastSoulSwap stored in targets[2] for the returned monster. */
void Ov002_ListCardsForBeastSoulSwap(int player, int unusedCard, int handIndex) {
    /* DUEL.players[player & 1].hand in steps: the plain form loads the two constants in the
     * other order. */
    int playerSize = sizeof(Ov002Player);
    Ov002Player *players = DUEL.players;
    int side = player & 1;
    u32 address = side * playerSize;
    Ov002CardWord *hand;
    int id;

    address += (u32)players;
    hand = ((Ov002Player *)address)->hand;
    id = hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != TYPE_BEAST) {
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
