#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"

int Ov002_CanActivateKuriboh(Ov002Effect *effect, Ov002Effect *previous) {
    int player;

    if (previous != 0) {
        return 0;
    }
    player = effect->player;
    if (TURN.turnPlayer == player) {
        return 0;
    }
    if (TURN.phase != BATTLE_PHASE) {
        return 0;
    }
    if (effect->event == EVENT_BEFORE_DAMAGE) {
        return player == ((DamageEvent *)&effect->value)->bits.target;
    }
    return 0;
}
