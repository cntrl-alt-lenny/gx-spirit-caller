#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, unsigned int player);

int Ov002_AiRepliesWithXingZhenHu(Ov002Effect *effect) {
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) >= 2;
}
