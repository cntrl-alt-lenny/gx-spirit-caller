#include "../game/ov002_ai.h"

extern int Ov002_AiRateLifeGain(int player);

int Ov002_AiShouldGainLife(Ov002Effect *effect) {
    return Ov002_AiRateLifeGain(effect->player);
}
