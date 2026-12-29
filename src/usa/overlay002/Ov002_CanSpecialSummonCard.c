#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

extern int Card_CanSpecialSummonByEffect(int a);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_GetCardNeededForSummon(int x);

/* Whether an effect may Special Summon this card for the player. Amazoness Tiger and 0x158b may be
 * face up only once. The cards 0x164a to 0x164f each need another card face up. */
int Ov002_CanSpecialSummonCard(int player, int cardId) {
    if (Card_CanSpecialSummonByEffect(cardId) == 0) {
        return 0;
    }
    if (Card_IsSpecialSummonOnly(cardId) != 0) {
        return 0;
    }
    switch (cardId) {
    case 0x158b:
    case AMAZONESS_TIGER:
        if (Ov002_CountFaceUpCardsOf(player, cardId) != 0) {
            return 0;
        }
        break;
    case 0x164a:
    case 0x164b:
    case 0x164c:
    case 0x164d:
    case 0x164e:
    case 0x164f:
        if (Ov002_CountFaceUpCardsOf(player, Card_GetCardNeededForSummon(cardId)) == 0) {
            return 0;
        }
        break;
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(player, cardId) != 0;
}
