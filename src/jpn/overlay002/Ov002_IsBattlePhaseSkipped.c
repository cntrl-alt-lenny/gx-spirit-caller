#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);

int Ov002_IsBattlePhaseSkipped(int player) {
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, FROZEN_SOUL) != 0) {
        return 1;
    }
    if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, 0x1502) != 0) {
        return 1;
    }
    return 0;
}
