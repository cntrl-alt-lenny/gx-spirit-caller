#include "../game/ov002_ai.h"

int Ov002_AiShouldGainLife(Ov002Effect *effect) {
    return Ov002_AiRateLifeGain(effect->player);
}
