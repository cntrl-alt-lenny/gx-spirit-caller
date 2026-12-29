#include "game/card_ids.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_effects.h"

enum { INFINITE_CARDS = 0x1401, ENERVATING_MIST = 0x1800 };

int Ov002_EnforceEndPhaseHandLimit(int turnPlayer) {
    if (Ov002_CountActiveCards(INFINITE_CARDS) == 0) {
        int limit = 6;
        if (Ov002_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, HIEROGLYPH_LITHOGRAPH) != 0) {
            limit = 7;
        }

        if (Ov002_CountActiveCardsOf(1 - turnPlayer, ENERVATING_MIST, -1) != 0) {
            limit = 5;
        }

        u32 count = gOv002_Duel.players[turnPlayer & 1].handCount;
        if (count > (u32)limit) {
            Ov002_RequestHandLimitDiscard(turnPlayer, count - limit);
            return 0;
        }
    }
    return 1;
}
