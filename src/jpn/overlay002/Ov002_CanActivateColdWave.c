#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateColdWave(Ov002Effect *effect) {
    int player;
    u32 flags;

    if (TURN.phase != MAIN_PHASE_1) {
        return 0;
    }
    player = effect->player & 1;
    flags = DUEL.players[player].slots[PLAYER_EFFECTS].flags;
    return ((flags >> 20) & 1) == 0;
}
