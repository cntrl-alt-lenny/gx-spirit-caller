#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesMonsterGate(Ov002Effect *effect) {
    return Ov002_AiFindPreferredTribute(effect->player, 0) >= 0;
}
