#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"

int Ov002_AiRepliesWithTimeSeal(Ov002Effect *effect) {
    return TURN.turnPlayer == effect->player;
}
