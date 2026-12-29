#include "../game/card_data.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);

/* The Type check always succeeds. */
int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId) {
    if (Ov002_IsSummonTypeAllowed(player, Card_GetType(cardId)) == 0) {
        return 0;
    }
    return Ov002_IsSummonAttributeValueAllowed(player, Card_GetAttribute(cardId)) != 0;
}
