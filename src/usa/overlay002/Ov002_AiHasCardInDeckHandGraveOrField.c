#include "../game/ov002_field.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiHasCardInDeckHandGraveOrField(int player, int cardId) {
    if (Ov002_CountInDeck(player, (unsigned short)cardId)) {
        return 1;
    }
    if (Ov002_CountInHand(player, cardId & 0xffff)) {
        return 1;
    }
    if (Ov002_CountInGraveByExactId(player, cardId)) {
        return 1;
    }
    return Ov002_CountSlotMatches(player, cardId) != 0;
}
