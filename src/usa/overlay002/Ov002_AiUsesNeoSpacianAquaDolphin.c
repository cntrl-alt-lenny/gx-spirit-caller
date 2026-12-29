#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesNeoSpacianAquaDolphin(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiGetHighestEligibleAttack(effect->player, ~0, 0) < 2000) {
        return 0;
    }
    return Ov002_AiCanPayDiscard(effect, previous);
}
