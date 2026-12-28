#include "../game/ov002_ai.h"

extern int Ov002_AiHasDiscardCandidate(int player);

int Ov002_AiCanPayDiscard(Ov002Effect *effect, Ov002Effect *previous) {
    return Ov002_AiHasDiscardCandidate(effect->player) != 0;
}
