#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesExchange(Ov002Effect *effect) {
    return Ov002_AiFindExchangeCard(1 - effect->player) >= 0;
}
