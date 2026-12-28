#include "../game/ov002_turn.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateDoraOfFate(Ov002Effect *effect) {
    return TURN.turnPlayer != effect->player;
}
