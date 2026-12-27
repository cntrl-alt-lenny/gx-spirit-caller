#include "../game/ov002_ai.h"

extern int Ov002_AiFindExchangeCard(unsigned int opponentPlayer);

int Ov002_AiUsesExchange(Ov002Effect *effect) {
    return Ov002_AiFindExchangeCard(1 - effect->player) >= 0;
}
