#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_EndPhaseRoyalWritOfTaxation(int turnPlayer) {
    if (Ov002_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, ROYAL_WRIT_OF_TAXATION) == 0) {
        return 1;
    }
    Ov002_QueueShowCardEffect(turnPlayer, ROYAL_WRIT_OF_TAXATION);
    Ov002_QueueRemoveSlotEffect(turnPlayer, PLAYER_EFFECTS, ROYAL_WRIT_OF_TAXATION, 0);
    Ov002_QueueLoseLifePointsByEffect(1 - turnPlayer, 1000, 1, ROYAL_WRIT_OF_TAXATION);
    return 0;
}
