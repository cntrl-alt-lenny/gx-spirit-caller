#include "../game/ov002_field.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiHasCardInHandOrField(int player, int cardId) {
    if (Ov002_CountInHand(player, (u16)cardId) != 0) {
        return 1;
    }
    return Ov002_CountSlotMatches(player, cardId) != 0;
}
