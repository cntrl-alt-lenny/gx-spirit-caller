#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_slot_effects.h"

int Ov002_IsBattlePhaseSkipped(int player) {
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, FROZEN_SOUL) != 0) {
        return 1;
    }
    if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, 0x1502) != 0) {
        return 1;
    }
    return 0;
}
