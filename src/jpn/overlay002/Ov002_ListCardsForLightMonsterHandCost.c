#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_leave_field.h"

void Ov002_ListCardsForLightMonsterHandCost(int player, int unusedCard, int handIndex) {
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    Ov002CardWord *hand = ((Ov002Player *)(offset + (int)&DUEL))->hand;
    unsigned int id = hand[handIndex].id;

    if (Card_IsMonster(id) != 0) {
        if (Ov002_CardHasAttribute(id, ATTR_LIGHT) != 0) {
            if (Ov002_GoesToGrave(COPY(hand[handIndex])) != 0) {
                Ov002_AddToCardList(player, HAND, handIndex);
            }
        }
    }
}
