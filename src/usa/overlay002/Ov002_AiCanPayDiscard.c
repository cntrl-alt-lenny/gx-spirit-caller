#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous) {
    return Ov002_AiHasDiscardCandidate(effect->player) != 0;
}
