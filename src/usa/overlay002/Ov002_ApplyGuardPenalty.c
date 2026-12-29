#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ApplyGuardPenalty(void) {
    int pass;

    for (pass = 0; pass < 2; pass++) {
        int player = TURN.turnPlayer ^ pass;
        if (Ov002_CountSlotEffects(player, PLAYER_EFFECTS, GUARD_PENALTY)) {
            Ov002_QueueShowCardEffect(player, GUARD_PENALTY);
            Ov002_QueueEffectDraw(player, 1);
            Ov002_QueueRemoveSlotEffect(player, PLAYER_EFFECTS, GUARD_PENALTY, 0);
            return 1;
        }
    }
    return 0;
}
