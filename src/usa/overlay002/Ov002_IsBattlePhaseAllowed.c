#include "game/ov002_ai_cards.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"

enum { D_D_BORDERLINE = 0x16d4 };

int Ov002_IsBattlePhaseAllowed(int player) {
    if (TURN.turnCount == 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, SOUL_EXCHANGE) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, MAKIU) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, THUNDER_OF_RULER) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x173F) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(0, D_D_BORDERLINE, -1) != 0 &&
            Ov002_CountInGraveByType(0, CARD_TYPE_SPELL) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(1, D_D_BORDERLINE, -1) != 0 &&
            Ov002_CountInGraveByType(1, CARD_TYPE_SPELL) == 0) {
        return 0;
    }
    return 1;
}
