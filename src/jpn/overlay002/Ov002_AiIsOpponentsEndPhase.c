#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_ai_event.h"

int Ov002_AiIsOpponentsEndPhase(Ov002Effect *effect) {
    if (TURN.turnPlayer != effect->player && TURN.phase == END_PHASE) {
        return 1;
    }
    return 0;
}
